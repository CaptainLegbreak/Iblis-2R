
## 2r-5d28 (claude), 2026-12-12 22:17:12

# Sphere-like shape setup (siblings 0x14101CF60 and 0x14102A400)

Stores radius squared at +0, a zeroed float pair at +4 (built with two xorps and unpcklps, stored with movsd), an int at +0xC copied through a stack slot in a 0x18 frame, and a zero dword at +0x10 (or +0x1C in the sibling).

Closest: hand-declared __m128 intrinsics for the pair and a volatile int local for +0xC give the right stores, but the compiler folds the unpack of two zeros into one xorps and uses the home area instead of a frame. Plain struct copies, bitfield and union locals, inline Make helpers and a constructor all collapse into two qword zero stores. The unfolded unpack and the frame look like a late cross-module inline (LTCG).
