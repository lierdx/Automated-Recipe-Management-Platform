'use strict';
/**
 * 配料机网络监控 - Node.js 本地服务
 * 职责：
 *  1. 作为唯一的 Modbus TCP 客户端连接配料控制器（192.168.1.101:502，单元号01）
 *  2. 周期轮询状态区/参数区寄存器，通过 WebSocket 推送给前端
 *  3. 接收前端写请求（命令/目标/参数），写操作间隔 >=100ms，写后回读验证
 *  4. 断线自动重连（设备空闲30s会踢客户端，因此必须重连）
 *
 * 启动：
 *   node server.js            连接真实设备
 *   node server.js --mock     内置模拟器（无硬件联调）
 * 环境变量：PLC_HOST / PLC_PORT / UNIT_ID / WEB_PORT / POLL_MS / MOCK=1
 */
const http = require('http');
const fs = require('fs');
const path = require('path');
const { WebSocketServer } = require('ws');
const _modbusSerial = require('modbus-serial');
// modbus-serial v8 将类直接作为模块导出，v7 及以下是具名导出 { ModbusRTU }，这里做兼容
const ModbusRTU = typeof _modbusSerial === 'function' ? _modbusSerial : (_modbusSerial.ModbusRTU || _modbusSerial.default);

// ---------------- 配置 ----------------
const CFG = {
  plcHost: process.env.PLC_HOST || '192.168.1.101',
  plcPort: Number(process.env.PLC_PORT || 502),
  unitId: Number(process.env.UNIT_ID || 1),
  webPort: Number(process.env.WEB_PORT || 8080),
  pollMs: Number(process.env.POLL_MS || 600),      // 轮询周期（不要快于200ms）
  paramsMs: Number(process.env.PARAMS_MS || 5000), // 参数区慢轮询
  writeGapMs: 100,                                 // 写命令最小间隔
  reconnectMs: 3000,                               // 断线重连间隔
  maxReadFail: 3,                                  // 连续读失败次数 -> 判定失联
  mock: process.env.MOCK === '1' || process.argv.includes('--mock'),
};

// ---------------- 寄存器地址 ----------------
const REG = {
  STATE: 1,        // 0x0001 状态字
  MATERIAL: 2,     // 0x0002 当前料号
  FAULT: 3,        // 0x0003 故障码
  TARE: 4,         // 0x0004 皮重 int16
  DRIFT: 5,        // 0x0005 零点漂移 int16, 0.1g
  ACC1: 16,        // 0x0010 料1累计
  TOTAL: 19,       // 0x0013 总累计
  TARGET1: 32,     // 0x0020 料1目标
  SWITCH: 48,      // 0x0030 快慢切换点
  TRACK_IDLE: 49,  // 0x0031 追踪空闲门槛
  TRACK_WIN: 50,   // 0x0032 追踪观察窗口
  PTOL1: 51,       // 0x0033 正允差
  NTOL1: 54,       // 0x0036 负允差
  CMD: 256,        // 0x0100 命令
};
const STATUS_READ = { addr: REG.STATE, len: 19 };    // 0x0001~0x0013 连读
const PARAMS_READ = { addr: REG.TARGET1, len: 25 };  // 0x0020~0x0038 连读（含目标）

const sleep = (ms) => new Promise((r) => setTimeout(r, ms));

// 互斥队列：保证同一时刻只有一条 Modbus 事务，且写间隔 >=100ms
function createMutex() {
  let tail = Promise.resolve();
  return (fn) => {
    const run = tail.then(fn, fn);
    tail = run.catch(() => {});
    return run;
  };
}

// ---------------- Mock 模拟器（无硬件联调） ----------------
class MockDevice {
  constructor() {
    this.regs = new Array(300).fill(0);
    // 初始参数
    this.regs[REG.TARGET1] = 500; this.regs[REG.TARGET1 + 1] = 300; this.regs[REG.TARGET1 + 2] = 200;
    this.regs[REG.SWITCH] = 80; this.regs[REG.TRACK_IDLE] = 10; this.regs[REG.TRACK_WIN] = 5;
    this.regs[REG.PTOL1] = 10; this.regs[REG.PTOL1 + 1] = 10; this.regs[REG.PTOL1 + 2] = 10;
    this.regs[REG.NTOL1] = 10; this.regs[REG.NTOL1 + 1] = 10; this.regs[REG.NTOL1 + 2] = 10;
    this.regs[REG.TARE] = 0xFFF8;      // 皮重 -8 g（int16）
    this.regs[REG.DRIFT] = 4;          // 漂移 0.4 g
    this._acc = [0, 0, 0];
    this._timer = setInterval(() => this._step(), 100);
  }
  on() {}                       // EventEmitter 兼容空实现
  setID() {}
  setTimeout() {}
  async connectTCP() { await sleep(120); }
  async close() { clearInterval(this._timer); }
  _step() {
    if (this.regs[REG.STATE] !== 1) return;
    const targets = [this.regs[REG.TARGET1], this.regs[REG.TARGET1 + 1], this.regs[REG.TARGET1 + 2]];
    const sw = this.regs[REG.SWITCH] / 100;
    const cur = this._acc.findIndex((a, i) => a < targets[i]);
    if (cur < 0) { this.regs[REG.STATE] = 2; return; }                 // 全部完成
    const t = targets[cur];
    const rate = this._acc[cur] < t * sw ? 60 : 12;                    // 快/慢速 g/s
    this._acc[cur] = Math.min(t, this._acc[cur] + rate * 0.1);         // 100ms 步进
    this.regs[REG.ACC1] = Math.round(this._acc[0]);
    this.regs[REG.ACC1 + 1] = Math.round(this._acc[1]);
    this.regs[REG.ACC1 + 2] = Math.round(this._acc[2]);
    this.regs[REG.TOTAL] = Math.round(this._acc[0] + this._acc[1] + this._acc[2]);
    this.regs[REG.MATERIAL] = cur + 1;
  }
  async readHoldingRegisters(addr, len) {
    const buf = Buffer.alloc(len * 2);
    for (let i = 0; i < len; i++) buf.writeUInt16BE(this.regs[addr + i] & 0xFFFF, i * 2);
    return { buffer: buf };
  }
  async writeRegister(addr, val) {
    if (addr === REG.CMD) {
      if (val === 1) { this._acc = [0, 0, 0]; this.regs[REG.ACC1] = this.regs[REG.ACC1 + 1] = this.regs[REG.ACC1 + 2] = 0; this.regs[REG.TOTAL] = 0; this.regs[REG.STATE] = 1; }
      else if (val === 2) this.regs[REG.STATE] = 0;
      else if (val === 3) this.regs[REG.STATE] = 5;
      return;
    }
    this.regs[addr] = val & 0xFFFF;
  }
  async writeRegisters(addr, values) {
    values.forEach((v, i) => { this.regs[addr + i] = v & 0xFFFF; });
  }
}

// ---------------- 后端核心 ----------------
class Backend {
  constructor() {
    this.client = null;
    this.connected = false;
    this.reconnecting = false;
    this.mutex = createMutex();
    this.lastOpAt = 0;
    this.readFail = 0;
    this.pollTimer = null;
    this.paramsTimer = null;
    this.reconnectTimer = null;
    this.wsSet = new Set();
    this.lastSnapshot = null;
    this.lastParams = null;
  }

  broadcast(obj) {
    const s = JSON.stringify(obj);
    for (const ws of this.wsSet) { if (ws.readyState === 1) ws.send(s); }
  }

  async start() {
    await this.connect();
  }

  async connect() {
    this.reconnecting = false;
    this.client = CFG.mock ? new MockDevice() : new ModbusRTU();
    if (!CFG.mock) {
      this.client.on('close', () => this.onLost('socket closed'));
    }
    try {
      await this.client.connectTCP(CFG.plcHost, { port: CFG.plcPort });
      this.client.setID(CFG.unitId);
      this.client.setTimeout(2000);
      this.connected = true;
      this.readFail = 0;
      this.lastOpAt = 0;
      console.log(`[CONN] 已连接 ${CFG.plcHost}:${CFG.plcPort}${CFG.mock ? ' (MOCK)' : ''}`);
      this.broadcast({ type: 'conn', connected: true, host: `${CFG.plcHost}:${CFG.plcPort}`, mock: CFG.mock });
      // 启动轮询
      this.pollTimer = setInterval(() => this.pollStatus(), CFG.pollMs);
      this.paramsTimer = setInterval(() => this.pollParams(), CFG.paramsMs);
      this.pollStatus().catch(() => {});
      this.pollParams().catch(() => {});
    } catch (e) {
      console.error('[CONN] 连接失败:', e.message);
      this.onLost(e.message);
    }
  }

  onLost(reason) {
    if (this.reconnecting) return;
    this.reconnecting = true;
    this.connected = false;
    clearInterval(this.pollTimer);
    clearInterval(this.paramsTimer);
    clearTimeout(this.reconnectTimer);
    try { this.client && this.client.close && this.client.close(() => {}); } catch (_) {}
    console.warn(`[CONN] 连接断开(${reason})，${CFG.reconnectMs}ms 后重连`);
    this.broadcast({ type: 'conn', connected: false, reason });
    this.reconnectTimer = setTimeout(() => this.connect(), CFG.reconnectMs);
  }

  // 断言连接可用
  ensureConn() {
    if (!this.connected || !this.client) throw new Error('设备未连接');
  }
  // 写操作最小间隔
  async gap() {
    const dt = Date.now() - this.lastOpAt;
    if (dt < CFG.writeGapMs) await sleep(CFG.writeGapMs - dt);
  }

  // ---- 轮询 ----
  async pollStatus() {
    if (!this.connected) return;
    try {
      const res = await this.mutex(async () => {
        this.ensureConn();
        const r = await this.client.readHoldingRegisters(STATUS_READ.addr, STATUS_READ.len);
        this.lastOpAt = Date.now();
        return r;
      });
      const b = res.buffer;
      const u16 = (i) => b.readUInt16BE(i * 2); // 第 i 个寄存器（16位大端）
      const snap = {
        state: u16(0),
        material: u16(1),
        fault: u16(2),
        tare: b.readInt16BE((REG.TARE - 1) * 2),          // int16 皮重
        drift: b.readInt16BE((REG.DRIFT - 1) * 2) / 10,   // 0.1g -> g
        acc: [
          b.readUInt16BE((REG.ACC1 - 1) * 2),
          b.readUInt16BE((REG.ACC1 + 1 - 1) * 2),
          b.readUInt16BE((REG.ACC1 + 2 - 1) * 2),
        ],
        total: b.readUInt16BE((REG.TOTAL - 1) * 2),
      };
      this.readFail = 0;
      this.lastSnapshot = snap;
      this.broadcast({ type: 'data', snapshot: snap, params: this.lastParams });
    } catch (e) {
      this.readFail++;
      console.warn('[POLL] 读取失败', this.readFail, e.message);
      if (this.readFail >= CFG.maxReadFail) this.onLost('连续读取失败');
    }
  }

  async pollParams() {
    if (!this.connected) return;
    try {
      const res = await this.mutex(async () => {
        this.ensureConn();
        const r = await this.client.readHoldingRegisters(PARAMS_READ.addr, PARAMS_READ.len);
        this.lastOpAt = Date.now();
        return r;
      });
      const b = res.buffer;
      const u16 = (i) => b.readUInt16BE(i * 2);
      this.lastParams = {
        targets: [u16(0), u16(1), u16(2)],
        switch: u16(16), trackIdle: u16(17), trackWin: u16(18),
        ptol: [u16(19), u16(20), u16(21)],
        ntol: [u16(22), u16(23), u16(24)],
      };
      this.broadcast({ type: 'params', params: this.lastParams });
    } catch (_) { /* 下个周期重试 */ }
  }

  // ---- 写接口 ----
  // 命令：1=启动 2=停止 3=急停；写后重读 0x0001 确认
  async writeCommand(cmd) {
    if (![1, 2, 3].includes(cmd)) throw new Error('非法命令值');
    return this.mutex(async () => {
      this.ensureConn();
      await this.gap();
      await this.client.writeRegister(REG.CMD, cmd);
      this.lastOpAt = Date.now();
      await sleep(120);              // 给设备执行留出时间
      await this.gap();
      const r = await this.client.readHoldingRegisters(REG.STATE, 1);
      this.lastOpAt = Date.now();
      return { ok: true, state: r.buffer.readUInt16BE(0) };
    });
  }

  // 目标重量：0x0020~0x0022，写后回读验证
  async writeTargets(values) {
    if (!Array.isArray(values) || values.length !== 3) throw new Error('目标数量错误');
    values.forEach((v) => {
      if (!Number.isInteger(v) || v < 1 || v > 9999) throw new Error('目标重量必须在 1~9999 之间');
    });
    return this.mutex(async () => {
      this.ensureConn();
      for (let i = 0; i < 3; i++) {
        await this.gap();
        await this.client.writeRegister(REG.TARGET1 + i, values[i]);
        this.lastOpAt = Date.now();
      }
      await this.gap();
      const r = await this.client.readHoldingRegisters(REG.TARGET1, 3);
      this.lastOpAt = Date.now();
      const readback = [r.buffer.readUInt16BE(0), r.buffer.readUInt16BE(2), r.buffer.readUInt16BE(4)];
      const ok = readback.every((v, i) => v === values[i]);
      if (!ok) throw new Error(`回读不一致: 写入[${values}] 读回[${readback}]`);
      return { ok: true, readback };
    });
  }

  // 参数：0x0030~0x0038 批量写9个寄存器（设备自动下发下位机并保存Flash）
  async writeParams(p) {
    const check = (name, v, min, max) => {
      if (!Number.isInteger(v) || v < min || v > max) throw new Error(`${name} 必须在 ${min}~${max} 之间`);
    };
    check('快慢切换点', p.switch, 50, 95);
    check('追踪空闲门槛', p.trackIdle, 1, 999);
    check('追踪观察窗口', p.trackWin, 1, 60);
    p.ptol.forEach((v, i) => check(`料${i + 1}正允差`, v, 0, 999));
    p.ntol.forEach((v, i) => check(`料${i + 1}负允差`, v, 0, 999));
    const arr = [p.switch, p.trackIdle, p.trackWin, ...p.ptol, ...p.ntol];
    return this.mutex(async () => {
      this.ensureConn();
      await this.gap();
      await this.client.writeRegisters(REG.SWITCH, arr);
      this.lastOpAt = Date.now();
      await this.gap();
      const r = await this.client.readHoldingRegisters(REG.SWITCH, 9);
      this.lastOpAt = Date.now();
      const readback = [];
      for (let i = 0; i < 9; i++) readback.push(r.buffer[i * 2] << 8 | r.buffer[i * 2 + 1]);
      const ok = readback.every((v, i) => v === arr[i]);
      if (!ok) throw new Error(`参数回读不一致: 写入[${arr}] 读回[${readback}]`);
      return { ok: true, readback };
    });
  }
}

// ---------------- HTTP + WebSocket ----------------
const backend = new Backend();

const server = http.createServer((req, res) => {
  if (req.url === '/' || req.url === '/index.html') {
    fs.readFile(path.join(__dirname, 'public', 'index.html'), (err, data) => {
      if (err) { res.writeHead(500); res.end('load index.html failed'); return; }
      res.writeHead(200, { 'Content-Type': 'text/html; charset=utf-8' });
      res.end(data);
    });
  } else {
    res.writeHead(404); res.end('not found');
  }
});

const wss = new WebSocketServer({ server });
wss.on('connection', (ws) => {
  backend.wsSet.add(ws);
  ws.send(JSON.stringify({ type: 'conn', connected: backend.connected, host: `${CFG.plcHost}:${CFG.plcPort}`, mock: CFG.mock }));
  if (backend.lastSnapshot) {
    ws.send(JSON.stringify({ type: 'data', snapshot: backend.lastSnapshot, params: backend.lastParams }));
  }
  if (backend.lastParams) {
    ws.send(JSON.stringify({ type: 'params', params: backend.lastParams }));
  }
  ws.on('message', (raw) => {
    let msg;
    try { msg = JSON.parse(raw.toString()); } catch (_) { return; }
    (async () => {
      try {
        if (msg.type === 'command') {
          const r = await backend.writeCommand(msg.cmd);
          ws.send(JSON.stringify({ type: 'writeResult', kind: 'command', cmd: msg.cmd, ...r }));
        } else if (msg.type === 'targets') {
          const r = await backend.writeTargets(msg.values);
          backend.lastParams = Object.assign({}, backend.lastParams, { targets: msg.values });
          ws.send(JSON.stringify({ type: 'writeResult', kind: 'targets', ...r }));
        } else if (msg.type === 'params') {
          const r = await backend.writeParams(msg.payload);
          backend.lastParams = msg.payload;
          ws.send(JSON.stringify({ type: 'writeResult', kind: 'params', ...r }));
        }
      } catch (e) {
        ws.send(JSON.stringify({ type: 'writeResult', kind: msg.type || 'unknown', ok: false, error: e.message }));
      }
    })();
  });
  ws.on('close', () => backend.wsSet.delete(ws));
  ws.on('error', () => backend.wsSet.delete(ws));
});

server.listen(CFG.webPort, () => {
  console.log(`[WEB ] 界面地址 http://localhost:${CFG.webPort}${CFG.mock ? '（MOCK 模拟模式）' : ''}`);
  console.log(`[PLC ] 目标设备 ${CFG.plcHost}:${CFG.plcPort} 单元号 ${CFG.unitId}`);
  backend.start().catch((e) => console.error(e));
});
