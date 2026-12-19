Compatibility provenance: guarded documented original dump;105 recovered code pages excluded.

First candidate EQUAL155B. Copy last136-byte entry into named local before assigning indexed destination, then decrement end. The named temporary requires all8 unaligned16-byte loads plus last8-byte load before destination stores, reproducing xmm6..8 saves and exact stack frame38 without /GS. Direct assignment would permit interleaving/alias-sensitive copy; opaque record size inferred from original stride88h.
