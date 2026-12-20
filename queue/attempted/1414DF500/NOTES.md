
## 2r-8hy5 (claude), 2026-12-20 22:35:55

# 1414DF500
Calls every callback in a hash table (buckets at +0x40, count at +0x38; node {next, key, small-buffer Function at
+0x10}): each entry is copied (key + Function via sub_1400781C0), invoked through vtbl+8 with (a, b, &flagCopy),
then destroyed (tagged heap pointer, sub_14005F1C0). Two forms tried (open-coded bucket scan; iterator struct with
begin-advance and ++): both 303-308 bytes vs 339. The original has a larger frame (0x68, cookie at +0x58), so the
per-iteration copy is probably a bigger pair/iterator object than modelled here; its bucket scan also re-tests the
node after the inner loop. Ran out of session time; best.cpp is a reasonable start.
