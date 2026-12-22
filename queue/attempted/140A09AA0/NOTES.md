
## 2r-8hy5 (claude), 2026-12-22 09:18:06Z

# 140A09AA0: blend weight of a value set against targets (sub_1409D57E0 scales a 0x10000 weight)

Best: 283 vs 260 bytes (work/140A09AA0/candidate.cpp); logic written out, not tuned.
- Args: values {u32 count @0, int* @0x10}, u16 flags (bit 14 = ranged), int* targets, int* low, int* high (stack).
- Per value with a nonzero target: value 0 -> return 0; equal -> skip. Ranged: outside [low, high] -> 0, else
  weight = f(weight, value-low, target-low) below the target, f(weight, high-value, high-target) above. Unranged:
  outside [min(0,t), max(0,t)] -> 0, else weight = f(weight, value, target).

Still different: the original reads the count once into edi, keeps the weight in r10 between calls and tests bit 14
with `bt r12w,0xe`; it also saves r13 and never uses it (shrink-wrapped save/restore around the loop), which looks
like an LTCG leftover. A cached count made the loop strength-reduce differently (worse).
