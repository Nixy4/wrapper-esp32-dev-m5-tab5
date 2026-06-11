# SIM7500/SIM7600 Series AT Command List

## Command Summary

| Command  | Description |
|----------|-------------|
| A/       | Re-issues the last command given |
| ATD      | Mobile originated call to dial a number |
| ATE      | Set command echo mode |
| ATH      | Disconnect existing connection |
| ATI      | Display product identification information |
| ATL      | Set monitor speaker loudness |
| ATM      | Set monitor speaker mode |
| +++      | Switch from data mode or ppp online mode to command mode |
| ATO      | Switch from command mode to data mode |
| ATQ      | Set result code presentation mode |
| ATS0     | Set number of rings before automatically answering the call |
| ATS3     | Set command line termination character |
| ATS4     | Set response formatting character |
| ATS5     | Set command line editing character |
| ATS6     | Pause before blind dialling |
| ATS7     | Set number of seconds to wait for connection completion |
| ATS8     | Set number of seconds to wait for comma dial modifier encountered in dial string of D command |
| ATS10    | Set connect delay after indicating the absence of data carrier |
| ATV      | TA response format |
| ATX      | Set connect result code format and monitor call progress |
| ATZ      | Reset default configuration |
| AT&C     | Set DCD function mode |
| AT&D     | Set DTR function mode |
| AT&E     | Set CONNECT Result Code Format About Speed |
| AT+GCAP  | Request complete TA capabilities list |
| AT+GMI   | Request manufacturer identification |
| AT+GMM   | Request TA model identification |
| AT+GMR   | Request TA revision identification of software release |
| AT+GOI   | Request global object identification |
| AT+GSN   | Request TA serial number identification (IMEI) |
| AT+ICF   | Set TE-TA control character framing |
| AT+IPR   | Set TE-TA fixed local rate |

## 2.2.1 A/ — Re-issues the Last Command Given

| Field                 | Value |
|-----------------------|-------|
| Execution Response    | Re-issues the previous Command |
| Parameter Saving Mode | NO_SAVE |
| Maximum Response Time | 120000ms |

**Example**

```
A/
+GCAP:+CGSM,+FCLASS,+DS
OK
```

## 2.2.2 ATD — Mobile Originated Call to Dial A Number

用于发起外呼数据呼叫，也可控制补充业务。

| Field                 | Value |
|-----------------------|-------|
| Syntax                | `ATD<n>[<mgsm>]` |
| Parameter Saving Mode | NO_SAVE |
| Maximum Response Time | Timeout set with ATS7 (data call) |

**Responses**

| Condition | Response |
|-----------|----------|
| ME error | `+CME ERROR: <err>` |
| No dial tone (ATX2 or ATX4) | `NO DIALTONE` |
| Busy (ATX3 or ATX4) | `BUSY` |
| Cannot establish connection | `NO CARRIER` |
| Remote does not answer | `NO ANSWER` |
| Connection successful (non-voice) | `CONNECT<text>` — TA switches to data mode |
| TA returns to command mode after call release | `OK` |

**Defined Values**

- `<n>`: 拨号字符串，含 `0-9, *, #, +, A, B, C`；V.25ter 修饰符（`,`, `T`, `P`, `!`, `W`, `@`）被忽略
- 紧急呼叫：`<n>` = 112（无需 SIM 卡）
- `<mgsm>` GSM 修饰符：
  - `I` — 激活 CLIR（隐藏己方号码）
  - `i` — 取消 CLIR（显示己方号码）
  - `G` — 激活封闭用户组
  - `g` — 取消封闭用户组

**Example**

```
ATD10086;
OK
VOICE CALL:BEGIN
```

---

## 2.2.3 ATD>\<mem>\<n> — Originate Call from Specified Memory

从指定电话簿存储器的指定位置发起呼叫。

| Field                 | Value |
|-----------------------|-------|
| Syntax                | `ATD><mem><n>[;]` |
| Maximum Response Time | Timeout set with ATS7 (data call) |
| Reference             | V.25ter |

**Responses**

| Condition | Response |
|-----------|----------|
| 语音呼叫成功 | `OK` + `VOICE CALL:BEGIN` |
| 数据呼叫成功 | `CONNECT [<text>]` |
| 指令执行失败 | `ERROR` |
| 连接恢复失败 | `NO CARRIER` |
| MT 相关错误 | `+CME ERROR: <err>` |

**Defined Values**

- `<mem>`: 电话簿存储器名称（参见 AT+CPBS）

  | 值 | 说明 |
  |----|------|
  | `"DC"` | ME 已拨电话列表 |
  | `"MC"` | ME 未接来电列表 |
  | `"RC"` | ME 已接来电列表 |
  | `"SM"` | SIM 电话簿 |
  | `"ME"` | UE 电话簿 |
  | `"FD"` | SIM 固定拨号电话簿 |
  | `"ON"` | MSISDN 列表 |
  | `"LD"` | 最近拨号电话簿 |
  | `"EN"` | 紧急号码 |

- `<n>`: 整数，内存位置索引（由 AT+CPBR 返回的范围内）
- `<;>`: 终止符 `;` 仅用于语音呼叫，数据/传真呼叫不得使用
- `<text>`: CONNECT 结果码字符串，格式参见 ATX/ATV/AT&E
- `<err>`: 业务失败结果码，格式参见 +CME ERROR 和 AT+CMEE

**Example**

```
ATD>SM3     //指定存储器 SM，索引 3
OK
VOICE CALL: BEGIN
```

---

## 2.2.4 ATD>\<n> — Originate Call from Active Memory

从当前活动电话簿的指定索引发起呼叫。电信运营商不支持此命令。

| Field                 | Value |
|-----------------------|-------|
| Syntax                | `ATD><n>[;]` |
| Maximum Response Time | Timeout set with ATS7 (data call) |
| Reference             | V.25ter |

**Responses**

| Condition | Response |
|-----------|----------|
| 语音呼叫成功 | `OK` + `VOICE CALL:BEGIN` |
| 数据呼叫成功 | `CONNECT [<text>]` |
| 指令执行失败 | `ERROR` |
| 连接恢复失败 | `NO CARRIER` |
| MT 相关错误 | `+CME ERROR: <err>` |

**Defined Values**

- `<n>`: 整数，当前活动内存的位置索引（由 AT+CPBR 返回的范围内）
- `<;>`: 终止符 `;` 仅用于语音呼叫，数据/传真呼叫不得使用
- `<text>`: CONNECT 结果码字符串，格式参见 ATX/ATV/AT&E
- `<err>`: 业务失败结果码，格式参见 +CME ERROR 和 AT+CMEE

**Example**

```
ATD>2;
OK
VOICE CALL: BEGIN
```

---

## 2.2.5 ATD>\<str> — Originate Call from Active Memory (2)

从当前活动电话簿中搜索匹配的号码名称发起呼叫。电信运营商不支持此命令。

| Field                 | Value |
|-----------------------|-------|
| Syntax                | `ATD><str>[;]` |
| Maximum Response Time | Timeout set with ATS7 (data call) |
| Reference             | V.25ter |

**Responses**

| Condition | Response |
|-----------|----------|
| 语音呼叫成功 | `OK` + `VOICE CALL:BEGIN` |
| 数据呼叫成功 | `CONNECT [<text>]` |
| 指令执行失败 | `ERROR` |
| 连接恢复失败 | `NO CARRIER` |
| MT 相关错误 | `+CME ERROR: <err>` |

**Defined Values**

- `<str>`: 字符串类型，应与被搜索内存中至少一条电话簿条目的字母数字字段相等；`<str>` 按照 AT+CSCS `<str>` 指定的当前 TE 字符集进行格式化，必须使用双引号
- `<;>`: 终止符 `;` 仅用于语音呼叫，数据/传真呼叫不得使用
- `<text>`: CONNECT 结果码字符串，格式参见 ATX/ATV/AT&E
- `<err>`: 业务失败结果码，格式参见 +CME ERROR 和 AT+CMEE

**Example**

```
ATD>"kobe";
OK
VOICE CALL: BEGIN
```

---

## 2.2.6 ATA — Call Answer

令远端摘机（接听来电）。若无来电呈递此命令，则返回 `NO CARRIER`。

| Field     | Value |
|-----------|-------|
| Syntax    | `ATA` |
| Reference | V.25ter |

**Responses**

| Condition | Response |
|-----------|----------|
| 语音呼叫接听成功 | `OK` + `VOICE CALL:BEGIN` |
| 数据呼叫，TA 进入数据模式 | `CONNECT` |
| 无连接或无来电 | `NO CARRIER` |

**Example**

```
ATA
VOICE CALL: BEGIN
OK
```
