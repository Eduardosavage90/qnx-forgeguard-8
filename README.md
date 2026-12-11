# QNX ForgeGuard 8.0

**Host Static Analyzer, IFS Security Auditor & Deterministic WCET Simulator for QNX Neutrino RTOS 8.0** (Category: *Developer Tooling & Host Tools* + *Best Codelab / Tutorial*).

## Live Application & Interactive Codelab
- **Live Host Console:** https://qnx-forgeguard-8.vercel.app
- **Step-by-Step Codelab / Tutorial:** https://github/com/Eduardosavage90/qnx-forgeguard-8/blob/main/CODELAB.md
- **Source Repository:** https://github/com/Eduardosavage90/qnx-forgeguard-8

## QNX 8.0 Engineering Evidence
- **`examples/autonomous_brake.c` & `examples/qnx8_target.build`:** Real `<sys/neutrino.h>` C source (`ChannelCreate`, `ThreadCtl`, `ClockCycles`, `SCHED_FIFO`) and `mkifs` IFS buildfile.
- **`web/qnx-analyzer.js`:** Host static analyzer detecting non-deterministic ISR `malloc()`/`printf()`, missing `PTHREAD_PRIO_INHERIT`, unprivileged `sched_priority > 63` without `PROCMGR_AID_PRIORITY`, and insecure `[uid=0 perms=0777]` IFS entries, while generating `qcc -Vgcc_ntox86_64` / `qcc -Vgcc_ntoaarch64le` Makefiles and QEMU boot targets.
- **`tests/qnx.test.js`:** Automated Node.js test suite (`npm test` -> `2/2 passing`).
