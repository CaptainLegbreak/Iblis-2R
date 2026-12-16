
## 2r-m2c9 (claude), 2026-12-16 14:50:32

# 0x141286A90 Message_141286A90::Clear

Parent: hasbits mask 0x1F, empty-string pointer cached once, 8-byte scalar at +0x20 zeroed (memset form gives the bits reload the original has; `nSecond = 0` drops it, 16 bytes short), strings at +0x18 (bit 1) and +0x28 (bit 2), inlined child at +0x30 (bit 4).
Child: mask 0x27, strings at +0x18/+0x20/+0x28/+0x30 (bits 0,1,2,5), then call 0x141288C60(this), hasbits, unknown fields.

The original never reloads g_0000000141DEAF58 inside the inlined child, although the parent's string stores come first (LTCG presumably knows the global's address is never taken). A child-local load always reloads in a unit; `const` global, `__restrict` pData and `__declspec(noalias)` did not help. Passing the cached pointer into the child (`Child::Clear(pEmpty)`, precedent 0x1411EF1F0) fixes the reload.

Best (15 bytes, best.cpp): child takes pEmpty and clears its strings through an inline `ClearString(p, pDefault)` helper; child is then byte-equal. Remaining: in the parent the registers are swapped: original keeps the reloaded hasbits in edx and loads the string pointers into rcx (reusing `this`'s register), ours uses ecx/rdx. Tried: helper in parent too, helper argument order, reference parameters, nested ifs, cached nBits, pEmpty before/after the memset, a dummy first parameter, a copy of the child pointer.
