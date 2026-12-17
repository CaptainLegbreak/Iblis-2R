
## 2r-mkh0 (esk), 2026-12-16 21:02:18

Locked reallocation with8-byte header size masking. Original157B baseline/11diff: ours preserves allocator returnRAX, puts header sizeRDX, then copies RAX toRCX; original overwritesRAX with header size and supplies destinationRBX toRCX. Four sources: direct minimum branch, std::min requested/old, inline header getter, reversed min order154B. Original register/scheduling context missing. Ordinary verified table/free declarations retained. Guarded documented original image; recovered pages excluded.
