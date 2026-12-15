# 0x14010D650

Detach a unit (state 1) from its link, then D2_ASSERT(!pUnit->pLink). Unaligned fields (+0x14, +0x34, +0x52) need pack(1). Matched first try; the D2_ASSERT's empty message argument is handled by the LTCG dropped-argument table.
