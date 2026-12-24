Compatibility: tested against the documented original image through the guarded runner; all 105 recovered pages remain excluded.

EQUAL: 156 bytes on the first candidate. Member lookup returns a 16-byte result through the hidden return slot: matching chain index and pointer to the bucket/next link. Uses the observed Murmur-style 64-bit mixing constants, with final low-32/high-shift fold, then follows indexed next links until key match or -1. The real member-return convention accounts for RCX=this, RDX=result, R8=key reference. No synthetic out-parameter or register constraints.
