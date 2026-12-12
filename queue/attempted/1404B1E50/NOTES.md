
## 2r-6yyw (claude), 2026-12-12 05:15:51

Everything matches except a dropped 5th argument: the original keeps a 0x38 frame and a real `call` (not a tail jump) but stores nothing at [rsp+0x20]. Declaring the callee 0x140365260 with a 5th `int` parameter and passing 0 gives the original byte for byte plus `mov dword [rsp+0x20],0` (8 bytes). The callee reads only rcx..r9, so LTCG dropped an unused 5th parameter; 0x140365260 is not in build/ltcg_dropped_args.json (too few call sites for the scan?). Adding it there (parameter 5, stack slot) would make this EQUAL with the source in best.cpp.
