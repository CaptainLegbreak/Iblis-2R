
## 2r-8hy5 (claude), 2026-12-14 11:06:15

# 0x1407C1590
Worker loop: until the stop byte at +0 is set, waits up to 10 ms on the condition variable at p1A0 (SRW lock at
+8), then calls sub_00000001407C1620(?, p1A0, nArg, 0xFF) until it returns false. The call to sub_00000001407C1620
sets no rcx (LTCG dropped its first argument) and build/ltcg_dropped_args.json does not list it, so the bytes
cannot match from source. Owner item: add sub_00000001407C1620 arg 0 to the list.
