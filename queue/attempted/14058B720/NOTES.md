
## 2r-f13m (claude), 2026-12-16 14:21:09

# 0x000000014058B720 notes

- Reconstructed down to 146 B vs 148 B (all stack offsets, registers, and instructions match except the state byte check at offset +0x29).
- The object state byte at offset 0xC8 is read as an atomic/volatile load in the original (zero-extended load into register then 8-bit compare against 4), while the object pointer stays live in `rcx` across that load without reloading from the local result struct.
- In a standalone translation unit without LTCG, passing `&tRes` to `0x1405AD0C0` marks `tRes` as address-escaped, so making `nState` `volatile` or using `__iso_volatile_load8` acts as an alias barrier and forces MSVC to reload `tRes.pObj` (153 B) or spill `pObj` to `rsi` (162 B). Under LTCG, `0x1405AD0C0` is known not to escape `&tRes` (which also explains why `SmartPtr` copy-ctor and destructor null-checks are folded away after `0x1409541D0`).
- Tried: `SmartPtr` + `FindResult` by value, `volatile unsigned char`, `__iso_volatile_load8`, bitfield `unsigned int : 8`, `switch`, `__restrict`, local pointer `pObj`, and `std:c++17`.
