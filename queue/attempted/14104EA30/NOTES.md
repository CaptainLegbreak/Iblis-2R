
## 2r-8hy5 (claude), 2026-12-14 13:17:53

14104EA30: same shape as 140F54A60 and 14102A490 (element stride 0x18, reference at +8). Its caller 14104EAC0 is the
same pattern one level up and calls it with rcx = data, r8d = count and no edx setup: this is an array Resize(pData,
nNew, nOld) instantiation with nNew = 0 propagated into the callee by whole-program optimization, which is why the
original negates r8d in place (neg r8d; movsxd rsi, r8d) after copying it. Written with the constant, ours negates a
copy and reloads. docs/MATCHING_LESSONS.md lists constants propagated into a callee as not covered yet.
