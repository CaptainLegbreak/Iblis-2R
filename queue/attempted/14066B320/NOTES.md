
## 2r-8hy5 (claude), 2026-12-14 08:49:10

## 2r-8hy5
- Spin wait: lock g_141D3A110 (EnterCriticalSection); while g_141D3A140 is set and g_141D3A138 is null, unlock, call sub_140750DD0(?, sub_140750C80()->p1A0, 2, 0xFF) and Sleep(0) when it returns false, then lock again; finally unlock and tail-call sub_14066B210(&g_141D3A110). The call to sub_140750DD0 sets no rcx (its first parameter is unused, LTCG dropped it; not in ltcg_dropped_args.json). Not written.
