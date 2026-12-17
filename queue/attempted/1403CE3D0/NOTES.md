
## 2r-lanes0709-esk (esk), 2026-12-17 09:24:30

Three scratch compiles:217baseline, explicit null/else ID/type plusversion219, separately unsignedID andtype223. Best219/native221: initial nullunit ID uses LEAR9D[RCX-1] fourbytes vsnativeMOVR9D,-1 sixbytes; allstatsetter bodies/versions andpacket operations correct, though packet setup instruction order differs. Declaration-only splitting does not help and was discarded. Native separate branchversion initialization recovered exactly after explicitelse. No bogus extra formals or padding.
