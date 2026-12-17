# R1-5 PRNG-371 软件加密基准报告

## 实验结论

在本机 Intel Core i5-10400 x86-64、Linux 和 GCC 12.3.0 `-O2` 下，对保存的 Cooja C 代码进行的 30 批软件基准中，**16,384 B 完整图像加密的批次均值中位数为 48.514 µs，按该时间计算为 2701.76 Mb/s**。每次包含原 `prng371_init()` 内部丢弃 2,000 个 64 位输出、以及 256 个 64 B 分块密钥流生成与 XOR。无网络传输、Cooja 调度、图片文件读写或 FPGA 操作。

**64 B 测量不满足预定精度标准**：空计时器调用对的中位数 15 ns 是块计时中位数约 10.18%，高于 1% 阈值。因此下面仅保留探索性原始结果，不建议作为论文定量结论。批量重复减少采样波动，但不能消除每块单独调用时钟造成的系统开销。

## 正确性及来源

- 使用原始 `cooja_experiment_materials/04_program_list/prng371.c/.h`，源码和图片来源与哈希见 `results/source_manifest.json`；benchmark 不修改原文件。
- 固定种子 `[1000,2000,3000,4000]`，预热 2,000 字后前 1,000 个 64 位字与既有参考向量一致；全部 16,384 密钥流字节与 `golden_prng.py` 调用的 `golden_371.so` 一致；解密恢复和重复密文一致。见 `results/correctness.json`。
- `image_data.h` 与原 BMP 解码后的 128×128 灰度像素一致；计算出的密文与历史加密 BMP 像素一致。两者作为辅助证据；历史 BMP 的完整生成链仍不单凭结果一致就视为全部独立证明。
- 实际基准同一 `encrypt()` 函数另以 `src/check_benchmark.c` 调用，其完整密文 SHA-256 为 `4a115fe6a5597c307e8243f6c6a5336551be70143a175badc5ff824e3878606f`，与 `correctness.json` 中的密文一致；该校验运行不属于计时样本。
- Python wrapper 是调用预编译 Golden 库的参考链；此处计时的是 Cooja 的 `prng371.c`，不是 Python、FPGA 或真实 IoT 节点性能。

## 测量统计

所有数值为 30 个正式批次的**每次操作批次均值**的中位数和四分位区间（Q1–Q3）。吞吐量统一为 Mb/s，按 `16384 × 8 / 时间（秒） / 10^6` 计算，取对应时间中位数；不等同于单次吞吐量的直接统计。

| 指标 | 中位数 | Q1–Q3 | 吞吐量 | 时钟开销判定 |
|---|---:|---:|---:|---|
| 初始化（含预热） | 14.802 µs | 14.679–14.920 µs | — | PASS |
| 软件首个可用 64 位输出（初始化、预热、一次输出） | 14.684 µs | 14.614–14.739 µs | — | PASS |
| 16,384 B 密钥流生成，不含初始化 | 26.365 µs | 26.141–26.816 µs | 4971.38 Mb/s | PASS |
| 64 B 生成密钥流和 XOR，连续状态 | 147.37 ns | 146.97–148.34 ns | — | **INSUFFICIENT** |
| 完整 16,384 B 图像加密，含初始化和预热 | 48.514 µs | 48.417–49.043 µs | 2701.76 Mb/s | PASS |

两项单独采样的初始化和首输出中位数可能因系统波动而呈现反序，不能据此推导单次 `next()` 的差分耗时。64 B 数值是每批对 256 个连续区块逐次计时后的平均值的中位数，不是所有单个区块样本的中位数；逐块原始值未单独保存。所有原始批次、5 批预热及 10,000 次空时钟读数见 `results/timings.csv`，完整最小/最大值及开销比见 `results/summary.json`。

## 方法与环境

`CLOCK_MONOTONIC` 名义分辨率 1 ns；空时钟调用对中位数 15 ns，未扣除。初始化与首输出每批 4,096 次；其余各项每批 2,048 次。校准期间各项累计被测时间均超过 50 ms；每个完整加密都独立重新初始化，密钥流分项在每次计时外重新初始化。64 B 分项每次初始化后连续处理 256 块，逐块计时并累计。

源码分开编译及链接，不使用 LTO：`gcc -O2 -Wall -Wextra -I src -c src/prng371.c`；`gcc -O2 -Wall -Wextra -I src -I inputs -c src/benchmark.c`；再以 `gcc -O2` 链接。计时后消费预分配输出；不含正确性检查或输出哈希开销。平台与命令详见 `results/environment.txt`，CPU 时间、峰值 RSS、起止时间及退出码见 `results/resource_usage.json`。

测试于 2026-12-17 10:17:37–10:17:53 UTC 执行，退出码 0，墙钟约 15.62 秒；测后系统 1/5/15 分钟 load average 为 0.83/0.95/0.86。该负载为测后快照，非连续监控；CPU 频率未固定，故结果为此平台和此运行条件下的测量，非硬实时保证。第一次启动因 `/usr/bin/time` 不存在而在计时程序启动前失败；已保留 `results/calibration_failed_attempt.log` 与空记录，成功运行使用 `wait4` 获取资源信息，没有覆盖任何实际测量结果。

## 可供作者决定的最小论文表格

| Software operation (16,384 B unless noted) | Median time | Throughput |
|---|---:|---:|
| Initialization, including 2,000-word warmup | 14.802 µs | — |
| First usable 64-bit word, including initialization and warmup | 14.684 µs | — |
| Keystream generation, initialization excluded | 26.365 µs | 4971.38 Mb/s |
| Complete encryption, initialization and warmup included | 48.514 µs | 2701.76 Mb/s |

建议表注明确：Cooja C 软件实现、256×64 B、小端、所用主机及 GCC `-O2`，30 批；排除 I/O 和通信。64 B 计时不纳入论文定量表。结果不直接与 FPGA 6.4 Gb/s 理论接口容量比较，不证明密码安全性。论文、Table 6、Table 7 与审稿回复未被修改。
