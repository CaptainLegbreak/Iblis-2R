
## 2r-mkh0 (esk), 2026-12-16 18:35:39

Compatibility provenance: compared through the guarded runner against the documented original dump; the 105 recovered code pages remain excluded.

Closest157B versus155B. This is erase-by-moving-back: move-construct the last32-byte entry, clear its owner pointer, move-assign fields into the indexed entry (freeing its previous owner before storing the new pointer), destroy the moved-from last entry, then decrement end. All ownership and alias/self-index paths are preserved.

Open part is prefix representation/register scheduling. A two-int pair at offset4 uses a general-register qword; original copies that pair through MOVSD/XMM0. Two-float struct/array forms169B; a four-aligned packed-double wrapper159B gets MOVSD but allocates other scalar fields to higher registers and retains this in rcx through destination calculation. Original caches this inrbx, reads offset16 first intoecx, usesr8d/edx for the other scalars and has save homes16B higher. Explicit field expansion157B; keeping a packed wrapper159B; by-value entry/owner assignment159B; genuine std::pair<int,int> from the pinned VC14.28+official SDK headers165B under both C++14 and17. Kept the clean original move-owner classes with the first157B source; no artificial operations or unsafe lifetime tricks.
