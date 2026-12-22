
## 2r-8hy5 (claude), 2026-12-20 22:35:55

# 1414DF500
Calls every callback in a hash table (buckets at +0x40, count at +0x38; node {next, key, small-buffer Function at
+0x10}): each entry is copied (key + Function via sub_1400781C0), invoked through vtbl+8 with (a, b, &flagCopy),
then destroyed (tagged heap pointer, sub_14005F1C0). Two forms tried (open-coded bucket scan; iterator struct with
begin-advance and ++): both 303-308 bytes vs 339. The original has a larger frame (0x68, cookie at +0x58), so the
per-iteration copy is probably a bigger pair/iterator object than modelled here; its bucket scan also re-tests the
node after the inner loop. Ran out of session time; best.cpp is a reasonable start.

## 2r-5fe7 (claude), 2026-12-22 08:01:32Z

# 0x1414DF500 (339 bytes): every instruction equal except the frame

candidate.cpp gives all 93 instructions; the only differences are 6 stack offsets. The original's frame is 0x68: the
shrink-wrapped rsi save goes to rcx's home slot ([rsp+90h]) and rdi's to [rsp+60h]. Ours is 0x78 with both saves
in the frame ([rsp+70h], [rsp+68h]); our compiler uses no home slot at all here.
What fixed the rest: the table's early return in the function itself, iterator tests `pNode > (Node*)0` (first) and
`!pNode` (second), a by-value copy of the {key, callable} pair, callable = tag word + 0x20 bytes of char storage.
No effect on the frame: member function or free, flag as int/unsigned char/8-byte struct, arguments as one-pointer
structs, arguments forwarded by reference, callable storage as pointers (no cookie), no key in the copy.
