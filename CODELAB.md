# Codelab: Auditing QNX 8.0 Buildfiles & Eliminating Priority Inversion

## Overview
Learn how to audit QNX SDP 8.0 `mkifs` buildfiles, detect non-deterministic calls in `<sys/neutrino.h>` C tasks, enforce `PTHREAD_PRIO_INHERIT`, and generate clean `qcc` cross-compilation Makefiles for QEMU targets.

## Step 1: Inspect the IFS Buildfile
Never expose `[uid=0 perms=0777]` on mission-critical binaries. Restrict permissions to `[uid=100 gid=100 perms=0750]` and drop root privileges via `procmgr_ability()`.

## Step 2: Eliminate ISR Heap Calls & Priority Inversion
1. Remove `malloc()`/`free()` inside `InterruptAttach` / `InterruptAttachEvent` handlers.
2. Initialize real-time mutexes with `pthread_mutexattr_setprotocol(&attr, PTHREAD_PRIO_INHERIT)`.
3. Verify priority ceilings (`sched_priority` 1..63 for unprivileged RT threads or explicit `PROCMGR_AID_PRIORITY`).

## Step 3: Cross-Compile for QNX 8.0 QEMU
Run `qcc -Vgcc_ntox86_64 -O2 -Wall autonomous_brake.c -o autonomous_brake` and build the bootable image via `mkifs qnx8_target.build qnx8.ifs`.
