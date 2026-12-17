
## 2r-mkh0 (esk), 2026-12-16 20:15:46

Compatibility: tested against the documented original image through the guarded runner; all 105 recovered pages remain excluded.

Best: 156 bytes, two differing bytes. The destructor installs two derived vtables, drops the intrusive reference at 60, destroys the shared object and frees it through the installed hook/default backend when last, then tears down the middle member and two bases. Canonical Member30 destructor, folded second-vtable alias, and hook-compatible fallback declarations were recovered from verified siblings 140F805E0/140EDE7B0.

All body instructions and relocations match except the RBX save/restore home: original caller+10/frame+38, ours caller+8/frame+30. Four source campaigns: initial flat declarations, canonical sibling adaptation, real base/middle/member ownership hierarchy, then labelled volatile approximations of compiler vptr ordering and the observed pointer read. The latter removes the load-hoisting discrepancy and leaves only the two home bytes. No invented formal, dead store, register constraint, or tool change was used to force the remaining slot. Genuine destructor ABI/context is the next lever; repeated generic home-slot spelling families are already negative elsewhere in this campaign.
