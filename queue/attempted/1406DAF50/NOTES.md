
## 2r-8hy5 (claude), 2026-12-14 08:49:10

## 2r-8hy5
- Spin wait: lock g_141E29390 (EnterCriticalSection); while g_141E293C0 is set and g_141E293B8 is null, unlock, call sub_1407C1620(?, sub_1407C14D0()->p1A0, 2, 0xFF) and Sleep(0) when it returns false, then lock again; finally unlock and tail-call sub_1406DAE40(&g_141E29390). The call to sub_1407C1620 sets no rcx (its first parameter is unused, LTCG dropped it; not in ltcg_dropped_args.json). Not written.
