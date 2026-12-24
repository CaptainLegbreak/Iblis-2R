
## 2r-cl1 (claude), 2026-12-11 18:20:16

D2R rewrite of PrintFrames: per-thread header ("Main Thread" via strncpy_s or "Thread 0x%08x"), thread name, stack base/used-space line, all appended with sub_140B6FAE0 (a printf-into-buffer helper), then a frame walk through a callback in r12 and sub_140B72B90. Not the 1.14d body.
