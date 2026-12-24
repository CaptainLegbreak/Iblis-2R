
## 2r-cl1 (claude), 2026-12-11 18:16:58

D2R rewrite: logs a separator, strftime("%Y-%m-%d %H:%M:%S") of the current time, OS name, then CPU vendor via cpuid (Intel/AMD/Unknown) through sub_14075F420; needs __cpuid declared without intrin.h
