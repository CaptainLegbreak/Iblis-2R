
## 2r-lanes0709-esk (esk), 2026-12-16 23:13:58

16B value array copy constructor zero initializes data/size/capacity; always allocatescount16 evenempty, sets cap63 andcopy-constructsrange then size. Faithful flat constructor177B vs176: native countRBP, selfRDI, endRSI, firstRBX; ours countR14, selfRDI, endRSI,firstRBX. Oneextra push-prefixbyte plus many registeroperandbytes, not a single differingbyte. Bitfield cap63/ownership model andconstsourceiterators inert177B. Ordinary delegating forceinline range constructor160B (loses original source count/iterator lifetime), rejected. Four grounded probes; no dummy register-use steering.
