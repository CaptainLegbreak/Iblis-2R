
## 2r-8osc (claude), 2026-12-22 05:33:24Z

2r-8osc. A protobuf message's deleting destructor; classes right. The only difference: the original has `mov rcx,[g_pAllocator]` right after the
call that frees the second repeated field and again after the string's free, and the final sized delete tests that rcx; ours has one load after
`test sil,1`. Tried 24 forms of the default-instance test and of the two frees.
