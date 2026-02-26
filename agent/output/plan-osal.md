## Plan: C++17 跨平台 OSAL 设计（Linux / FreeRTOS / CMSIS-RTOS V2）

### TL;DR
在现有 `interface-embedded` 组件骨架上，构建一套完整的 CRTP 静态多态 OSAL，覆盖 CMSIS-RTOS V2 全部原语（Thread、Mutex、Semaphore、MessageQueue、EventFlags、Timer、MemoryPool），加上 Logger 和 Delay 自由函数。采用 `badcode/osal2` 的 `if constexpr` + lambda dispatch 模式（最少样板代码），清理并替代 `badcode/` 中的 3 套旧实现。提供 4 套后端：FreeRTOS（直接调用 FreeRTOS API，不依赖 wrapper-esp32）、CMSIS-RTOS V2、POSIX（pthread）、C++ Std（std::thread）。ESP-IDF 构建通过 Kconfig 选择后端，非 ESP-IDF 构建通过 CMake option 选择。

---

### 架构层次

```
应用代码
  ↓ 包含 osal/thread.hpp（条件分发头，自动选后端）
osal::ability 层  ← CRTP 接口定义（平台无关）
  ↑ 继承
osal::derived 层  ← 4 套后端实现
  ↓ 调用
原生 OS API（FreeRTOS / CMSIS-RTOS V2 / pthread / std::thread）
```

---

### 目录结构

```
components/interface-embedded/src/osal/
├── thread.hpp                    ← 条件分发头 → derived/xxx/thread.hpp
├── mutex.hpp                     ← 条件分发头
├── semaphore.hpp                 ← 条件分发头
├── message_queue.hpp             ← 条件分发头
├── event_flags.hpp               ← 条件分发头
├── timer.hpp                     ← 条件分发头
├── memory_pool.hpp               ← 条件分发头
├── delay.hpp                     ← 条件分发头
├── logger.hpp                    ← 条件分发头（已存在，需更新）
├── types.hpp                     ← 公共类型（Priority枚举、Status枚举、超时常量）
├── lock_guard.hpp                ← RAII LockGuard<MutexType>（平台无关）
│
├── ability/                      ← CRTP 接口基类
│   ├── dispatch.hpp              ← 公共 Dispatch/Query CRTP mixin
│   ├── thread.hpp                ← ThreadAbility<D>
│   ├── mutex.hpp                 ← MutexAbility<D>
│   ├── semaphore.hpp             ← SemaphoreAbility<D>
│   ├── message_queue.hpp         ← MessageQueueAbility<D, T>
│   ├── event_flags.hpp           ← EventFlagsAbility<D>
│   ├── timer.hpp                 ← TimerAbility<D>
│   ├── memory_pool.hpp           ← MemoryPoolAbility<D, T, BlockSize>
│   └── logger.hpp                ← LoggerAbility<D>（已存在空壳，需填充）
│
└── derived/
    ├── freertos/                 ← FreeRTOS 后端（直接调用 FreeRTOS API）
    │   ├── thread.hpp            ← class Thread : public ThreadAbility<Thread>
    │   ├── mutex.hpp
    │   ├── semaphore.hpp
    │   ├── message_queue.hpp
    │   ├── event_flags.hpp
    │   ├── timer.hpp
    │   ├── memory_pool.hpp
    │   ├── delay.hpp
    │   └── logger.hpp
    ├── cmsis-rtos2/              ← CMSIS-RTOS V2 后端
    │   ├── thread.hpp            ← 调用 osThreadNew/osThreadTerminate
    │   ├── mutex.hpp             ← 调用 osMutexNew/osMutexAcquire
    │   ├── semaphore.hpp         ← 调用 osSemaphoreNew/osSemaphoreAcquire
    │   ├── message_queue.hpp     ← 调用 osMessageQueuePut/Get
    │   ├── event_flags.hpp       ← 调用 osEventFlagsSet/Wait
    │   ├── timer.hpp             ← 调用 osTimerNew/osTimerStart
    │   ├── memory_pool.hpp       ← 调用 osMemoryPoolAlloc/Free
    │   ├── delay.hpp             ← 调用 osDelay/osDelayUntil
    │   └── logger.hpp            ← printf 或自定义
    ├── posix/                    ← POSIX 后端
    │   ├── thread.hpp            ← pthread_create/join
    │   ├── mutex.hpp             ← pthread_mutex_t
    │   ├── semaphore.hpp         ← sem_t
    │   ├── message_queue.hpp     ← pthread_mutex + pthread_cond + std::deque
    │   ├── event_flags.hpp       ← pthread_mutex + pthread_cond + atomic bitmask
    │   ├── timer.hpp             ← timer_create(POSIX) 或 timerfd
    │   ├── memory_pool.hpp       ← 固定块大小 free-list + malloc
    │   ├── delay.hpp             ← nanosleep / clock_nanosleep
    │   └── logger.hpp            ← syslog 或 fprintf(stderr)
    └── cppstd/                   ← C++ Standard Library 后端
        ├── thread.hpp            ← std::thread
        ├── mutex.hpp             ← std::mutex / std::recursive_mutex
        ├── semaphore.hpp         ← std::counting_semaphore (C++20) 或 condvar 模拟
        ├── message_queue.hpp     ← std::mutex + std::condition_variable + std::deque
        ├── event_flags.hpp       ← std::mutex + std::condition_variable + atomic bitmask
        ├── timer.hpp             ← std::thread + std::condition_variable 模拟
        ├── memory_pool.hpp       ← std::pmr::synchronized_pool_resource 或自定义 free-list
        ├── delay.hpp             ← std::this_thread::sleep_for
        └── logger.hpp            ← std::cout / fprintf
```

---

### Steps

#### Step 1: 公共类型和基础设施

在 types.hpp 中定义：
- `enum class OsStatus { Ok, Error, Timeout, NoMemory, NotFound }` — 统一返回值（对齐 `osStatus_t`）
- `enum class ThreadPriority { Idle=0, Low=10, BelowNormal=25, Normal=50, AboveNormal=60, High=75, Realtime=99 }` — 归一化优先级（0-100），各后端通过 `MapPriority()` 静态方法映射到平台范围
- `constexpr uint32_t WaitForever = 0xFFFFFFFF` — 无限等待常量
- `using ThreadFunc = std::function<void(void*)>` / `using TimerFunc = std::function<void(void*)>`

在 ability/dispatch.hpp 中提取公共 CRTP dispatch 辅助模板：
- `Dispatch(Fn&&, Args&&...)` — 有条件调用（void 返回类型）
- `Query(Ret fallback, Fn&&)` — 有条件查询（带返回值和默认值）
- `Invoke(Fn&&, Args&&...)` — 必须实现的调用（无 fallback，编译失败则报错）

这是从 `badcode/osal2/` 中提炼的模式，所有 Ability 类通过 `protected` 继承共享。

#### Step 2: 定义 8+1 个 Ability CRTP 接口

每个文件在 ability/ 目录下。所有方法使用 `if constexpr` + lambda SFINAE 做 dispatch，必需方法用 `Invoke`（编译期强制），可选方法用 `Dispatch`/`Query`（静默降级）。

**ThreadAbility\<D\>** — ability/thread.hpp
| 方法 | 必需/可选 | 签名 |
|---|---|---|
| `Create` | 必需 | `OsStatus Create(const char* name, ThreadFunc fn, void* arg, uint32_t stack_size, ThreadPriority priority)` |
| `Terminate` | 必需 | `OsStatus Terminate()` |
| `Suspend` | 可选 | `OsStatus Suspend()` |
| `Resume` | 可选 | `OsStatus Resume()` |
| `SetPriority` | 可选 | `OsStatus SetPriority(ThreadPriority)` |
| `GetPriority` | 可选 | `ThreadPriority GetPriority() const` |
| `GetName` | 可选 | `const char* GetName() const` |
| `GetStackSize` | 可选 | `uint32_t GetStackSize() const` |
| `SetAffinity` | 可选 | `OsStatus SetAffinity(int core)` |
| `Join` | 可选 | `OsStatus Join()` |
| `Detach` | 可选 | `OsStatus Detach()` |
| `IsRunning` | 可选 | `bool IsRunning() const` |

**MutexAbility\<D\>** — ability/mutex.hpp
| 方法 | 必需/可选 | 签名 |
|---|---|---|
| `Create` | 必需 | `OsStatus Create(bool recursive = false)` |
| `Delete` | 必需 | `OsStatus Delete()` |
| `Lock` | 必需 | `OsStatus Lock(uint32_t timeout_ms = WaitForever)` |
| `Unlock` | 必需 | `OsStatus Unlock()` |
| `TryLock` | 可选 | `OsStatus TryLock()` |

**SemaphoreAbility\<D\>** — ability/semaphore.hpp
| 方法 | 必需/可选 | 签名 |
|---|---|---|
| `Create` | 必需 | `OsStatus Create(uint32_t max_count, uint32_t initial_count)` |
| `Delete` | 必需 | `OsStatus Delete()` |
| `Acquire` | 必需 | `OsStatus Acquire(uint32_t timeout_ms = WaitForever)` |
| `Release` | 必需 | `OsStatus Release()` |
| `GetCount` | 可选 | `uint32_t GetCount() const` |

**MessageQueueAbility\<D, T\>** — ability/message_queue.hpp
| 方法 | 必需/可选 | 签名 |
|---|---|---|
| `Create` | 必需 | `OsStatus Create(uint32_t capacity)` |
| `Delete` | 必需 | `OsStatus Delete()` |
| `Put` | 必需 | `OsStatus Put(const T& msg, uint32_t timeout_ms = WaitForever)` |
| `Get` | 必需 | `OsStatus Get(T& msg, uint32_t timeout_ms = WaitForever)` |
| `PutToFront` | 可选 | `OsStatus PutToFront(const T& msg, uint32_t timeout_ms = WaitForever)` |
| `GetCount` | 可选 | `uint32_t GetCount() const` |
| `GetCapacity` | 可选 | `uint32_t GetCapacity() const` |
| `Reset` | 可选 | `OsStatus Reset()` |

**EventFlagsAbility\<D\>** — ability/event_flags.hpp
| 方法 | 必需/可选 | 签名 |
|---|---|---|
| `Create` | 必需 | `OsStatus Create()` |
| `Delete` | 必需 | `OsStatus Delete()` |
| `Set` | 必需 | `uint32_t Set(uint32_t flags)` |
| `Clear` | 必需 | `uint32_t Clear(uint32_t flags)` |
| `Wait` | 必需 | `uint32_t Wait(uint32_t flags, bool wait_all, bool auto_clear, uint32_t timeout_ms = WaitForever)` |
| `Get` | 可选 | `uint32_t Get() const` |

**TimerAbility\<D\>** — ability/timer.hpp
| 方法 | 必需/可选 | 签名 |
|---|---|---|
| `Create` | 必需 | `OsStatus Create(const char* name, TimerFunc callback, void* arg, uint32_t period_ms, bool auto_reload)` |
| `Delete` | 必需 | `OsStatus Delete()` |
| `Start` | 必需 | `OsStatus Start()` |
| `Stop` | 必需 | `OsStatus Stop()` |
| `SetPeriod` | 可选 | `OsStatus SetPeriod(uint32_t period_ms)` |
| `IsRunning` | 可选 | `bool IsRunning() const` |

**MemoryPoolAbility\<D, T\>** — ability/memory_pool.hpp
| 方法 | 必需/可选 | 签名 |
|---|---|---|
| `Create` | 必需 | `OsStatus Create(uint32_t block_count)` |
| `Delete` | 必需 | `OsStatus Delete()` |
| `Alloc` | 必需 | `T* Alloc(uint32_t timeout_ms = 0)` |
| `Free` | 必需 | `OsStatus Free(T* block)` |
| `GetCount` | 可选 | `uint32_t GetCount() const` |
| `GetFreeCount` | 可选 | `uint32_t GetFreeCount() const` |

**LoggerAbility\<D\>** — 更新 ability/logger.hpp，沿用 `badcode/osal2/ability/logger.hpp` 的 `LogDispatch` 模式（fallback 到 `printf`），保留 `SetTags` / `Verbose` / `Debug` / `Info` / `Warning` / `Error` / `Fatal` 接口。

#### Step 3: Delay 自由函数接口

在 ability/delay.hpp 中定义（非 CRTP，纯自由函数接口）：
- `void Delay(uint32_t ms)` — 毫秒延时
- `void DelayUntil(uint32_t* previous_wake, uint32_t increment_ms)` — 绝对延时
- `uint32_t GetTickCount()` — 获取系统 tick
- `uint32_t GetTickFreq()` — 获取 tick 频率

每个后端在 `derived/xxx/delay.hpp` 中通过 `inline` 函数实现：
- FreeRTOS: `vTaskDelay(pdMS_TO_TICKS(ms))`
- CMSIS: `osDelay(ms)` / `osDelayUntil()`
- POSIX: `nanosleep()` / `clock_gettime()`
- C++ Std: `std::this_thread::sleep_for()`

#### Step 4: LockGuard 工具

在 lock_guard.hpp 中实现平台无关的 RAII Lock Guard：
```
template <typename MutexType>
class LockGuard { /* 构造 Lock、析构 Unlock、禁用拷贝 */ };
```
要求 `MutexType` 有 `Lock()` 和 `Unlock()` 方法（duck typing，与任意 `MutexAbility` 派生类兼容）。

#### Step 5: 实现 4 套后端

**5a. FreeRTOS 后端** — derived/freertos/

直接调用 FreeRTOS API（**不依赖 wrapper-esp32**），参考 `badcode/osal/derived/esp-idf/` 的现有实现和 `wrapper-esp32/src/wrapper/freertos.hpp` 的完整 API 覆盖。关键细节：
- `Thread::CreateImpl` 使用 `xTaskCreatePinnedToCore`（多核）/ `xTaskCreate`（单核），通过 `#ifdef CONFIG_FREERTOS_UNICORE` 条件编译
- `Mutex::CreateImpl` 区分 `xSemaphoreCreateMutex` / `xSemaphoreCreateRecursiveMutex`
- `Semaphore::CreateImpl` 使用 `xSemaphoreCreateCounting`
- `MessageQueue::CreateImpl` 使用 `xQueueCreate`，Put/Get 用 `xQueueSend`/`xQueueReceive`
- `EventFlags::CreateImpl` 使用 `xEventGroupCreate`
- `Timer::CreateImpl` 使用 `xTimerCreate`
- `MemoryPool` 无原生 FreeRTOS 支持，实现为自旋锁保护的 free-list + 静态数组（或使用 `pvPortMalloc` 的固定块池）
- 对于 ISR 安全变体，在每个类中可选提供 `XxxFromISR` 方法（仅 FreeRTOS 后端特有，不进入通用 Ability 接口）

**5b. CMSIS-RTOS V2 后端** — derived/cmsis-rtos2/

直接对应 CMSIS-RTOS V2 API：
- `Thread` → `osThreadNew` / `osThreadTerminate` / `osThreadSuspend` / `osThreadResume`
- `Mutex` → `osMutexNew(osMutexRecursive|osMutexPrioInherit)` / `osMutexAcquire` / `osMutexRelease`
- `Semaphore` → `osSemaphoreNew` / `osSemaphoreAcquire` / `osSemaphoreRelease`
- `MessageQueue` → `osMessageQueuePut` / `osMessageQueueGet`
- `EventFlags` → `osEventFlagsNew` / `osEventFlagsSet` / `osEventFlagsWait`
- `Timer` → `osTimerNew` / `osTimerStart` / `osTimerStop`
- `MemoryPool` → `osMemoryPoolAlloc` / `osMemoryPoolFree`
- `Delay` → `osDelay` / `osDelayUntil`
- `OsStatus` 直接映射 `osStatus_t`

头文件保护：`#include "cmsis_os2.h"`，需要用户工程提供 CMSIS 头文件路径。

**5c. POSIX 后端** — derived/posix/

参考 `badcode/osal/derived/posix/` 的现有实现，补充缺失模块：
- `Thread` → `pthread_create` / `pthread_join` / `pthread_cancel`（已有 badcode 实现）
- `Mutex` → `pthread_mutex_t` + `PTHREAD_MUTEX_RECURSIVE` 属性（已有 badcode 实现）
- `Semaphore` → `sem_t`（`sem_init` / `sem_wait` / `sem_timedwait` / `sem_post`）
- `MessageQueue` → `pthread_mutex_t` + `pthread_cond_t` + `std::deque<T>`（已有 badcode 实现）
- `EventFlags` → `pthread_mutex_t` + `pthread_cond_t` + `std::atomic<uint32_t>`（已有 badcode 实现）
- `Timer` → `timer_create(CLOCK_MONOTONIC, SIGEV_THREAD)` 或备选 `timerfd_create`（已有 badcode 实现）
- `MemoryPool` → `pthread_mutex_t` 保护的 free-list + 预分配 `std::vector<uint8_t>`
- `Delay` → `clock_nanosleep(CLOCK_MONOTONIC)` / `clock_gettime()`

**5d. C++ Std 后端** — derived/cppstd/

参考 `badcode/osal/derived/cppstd/` 的现有实现，补充缺失模块：
- `Thread` → `std::thread`（已有 badcode 实现）
- `Mutex` → `std::mutex` / `std::recursive_mutex` + `std::unique_lock`（已有 badcode 实现）
- `Semaphore` → `std::mutex` + `std::condition_variable` + `uint32_t count_`（C++17 无原生支持，需手动实现计数信号量）
- `MessageQueue` → `std::mutex` + `std::condition_variable` + `std::deque<T>`（已有 badcode 实现）
- `EventFlags` → `std::mutex` + `std::condition_variable` + `std::atomic<uint32_t>`（已有 badcode 实现）
- `Timer` → 独立 `std::thread` + `std::condition_variable` 实现定时回调（已有 badcode 实现）
- `MemoryPool` → `std::mutex` 保护的 free-list + `std::aligned_storage`
- `Delay` → `std::this_thread::sleep_for(std::chrono::milliseconds(ms))`

#### Step 6: 条件分发头

每个原语在 src/osal/ 下有一个同名分发头，模式统一（参照现有 `osal/logger.hpp`）：

```
// osal/thread.hpp
#if CONFIG_INTERFACE_EMBEDDED_OSAL_FREERTOS
  #include "osal/derived/freertos/thread.hpp"
#elif CONFIG_INTERFACE_EMBEDDED_OSAL_CMSIS_RTOS2
  #include "osal/derived/cmsis-rtos2/thread.hpp"
#elif CONFIG_INTERFACE_EMBEDDED_OSAL_POSIX
  #include "osal/derived/posix/thread.hpp"
#elif CONFIG_INTERFACE_EMBEDDED_OSAL_CPP_STD
  #include "osal/derived/cppstd/thread.hpp"
#else
  #error "No OSAL backend selected"
#endif
```

同时提供 `osal/osal.hpp` 主头文件，一次性包含所有分发头。

#### Step 7: 更新 Kconfig 和 CMake

**Kconfig** — 修改 Kconfig.projbuild：
- 将现有 `ESP-IDF` 选项重命名为 `FreeRTOS`（`CONFIG_INTERFACE_EMBEDDED_OSAL_FREERTOS`），因为实际不依赖 ESP-IDF 特有 API，只依赖 FreeRTOS
- 新增 `CMSIS-RTOS V2` 选项（`CONFIG_INTERFACE_EMBEDDED_OSAL_CMSIS_RTOS2`）
- 保留 `POSIX` 和 `C++ Standard Library`

**CMake** — 修改 cmake/esp-idf.cmake：
- 按后端选择对应 `derived/xxx/` 为 include 路径
- FreeRTOS 后端 `REQUIRES freertos`（不再需要 `wrapper-esp32`）
- CMSIS 后端添加外部 `CMSIS_RTOS2_INCLUDE_DIR` 变量配置

新增 cmake/standalone.cmake：
- 为非 ESP-IDF 构建环境提供标准 CMake target（`add_library(osal INTERFACE)`）
- 通过 `option(OSAL_BACKEND "Backend" "cppstd")` 选择后端

#### Step 8: 清理 `badcode/`

所有新代码就位并通过测试后，删除 badcode/ 目录。在此之前，`badcode/` 中的实现作为参考模板。

---

### 原语 API 到各后端的映射一览

| OSAL 方法 | FreeRTOS | CMSIS-RTOS V2 | POSIX | C++ Std |
|---|---|---|---|---|
| `Thread::Create` | `xTaskCreatePinnedToCore` | `osThreadNew` | `pthread_create` | `std::thread(...)` |
| `Thread::Terminate` | `vTaskDelete` | `osThreadTerminate` | `pthread_cancel` | `RequestStop()+join` |
| `Thread::Suspend/Resume` | `vTaskSuspend/Resume` | `osThreadSuspend/Resume` | 不支持（no-op） | 不支持（no-op） |
| `Mutex::Lock` | `xSemaphoreTake` | `osMutexAcquire` | `pthread_mutex_timedlock` | `unique_lock::try_lock_for` |
| `Semaphore::Acquire` | `xSemaphoreTake` | `osSemaphoreAcquire` | `sem_timedwait` | `condvar.wait_for` |
| `MessageQueue::Put` | `xQueueSend` | `osMessageQueuePut` | `condvar+deque` | `condvar+deque` |
| `EventFlags::Wait` | `xEventGroupWaitBits` | `osEventFlagsWait` | `condvar+atomic` | `condvar+atomic` |
| `Timer::Start` | `xTimerStart` | `osTimerStart` | `timer_settime` | `thread+condvar` |
| `MemoryPool::Alloc` | `free-list+portMALLOC` | `osMemoryPoolAlloc` | `free-list+malloc` | `free-list+new` |
| `Delay(ms)` | `vTaskDelay(pdMS_TO_TICKS)` | `osDelay` | `clock_nanosleep` | `sleep_for` |

---

### 关键设计决策

- **`if constexpr` dispatch（osal2 风格）** 优于 **SFINAE Helper 对（osal 风格）**：boilerplate 更少，编译错误更友好，且同样实现必需/可选方法区分
- **FreeRTOS 后端直接调用 FreeRTOS API**，不委托 `wrapper-esp32`：保持 OSAL 组件独立性，`wrapper-esp32` 继续专注 ESP-IDF 生态封装（LCD/I2C/SPI 等）
- **超时统一用毫秒 `uint32_t`**，各后端内部转换（FreeRTOS `pdMS_TO_TICKS`、POSIX `timespec`、C++ `chrono::milliseconds`）
- **优先级归一化 0-100**，通过 `MapPriority()` 静态方法映射到平台范围
- **ISR 变体不进入通用 Ability 接口**：`XxxFromISR` 仅作为 FreeRTOS 后端特有的额外方法，通过平台特定头文件直接访问
- **Kconfig `ESP-IDF` 重命名为 `FreeRTOS`**：反映实际依赖（OSAL 不使用 ESP-IDF 特有 API，仅 FreeRTOS 原语）

---

### Verification

1. **编译测试**：分别在 ESP-IDF 环境（`idf.py build` + 4 种 Kconfig 后端）和 Linux host（`cmake -DOSAL_BACKEND={posix,cppstd}`）下编译通过
2. **单元测试**：在 `test/` 目录下编写后端无关的测试用例（Thread 创建/销毁、Mutex 互斥、Queue 先进先出、Timer 回调触发），Linux host 上用 `ctest` 运行 POSIX 和 C++ Std 后端
3. **集成测试**：在现有 ESP-IDF example 工程中，将 `app-main.cpp` 中一个简单任务改为使用 `osal::Thread` 替代 `wrapper::Task`，验证功能等价
4. **API 对齐检查**：逐项验证 CMSIS-RTOS V2 后端的每个方法签名是否正确映射到 `cmsis_os2.h` 函数

---

这是方案草案，请审阅。如有需要调整的地方（比如原语 API 的增减、命名风格、后端优先级等），请告知。