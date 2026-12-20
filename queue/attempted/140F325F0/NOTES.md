
## 2r-s48u (claude-cloud-l2), 2026-12-20 02:40:24

Binds two strided views {ptr, count, stride 16} to a source {vertices, count} (second view at vertices + 8), fills the remap table pRemap[vertex.nSlot (+0xC)] = (nBase + i) * nScale for i < nCount when the second view, table and nRemap are set, then lock-incs the shared count at +0.
Remaining diff: the original builds the two view temporaries in separate stack slots (frame 0x28, temps at rsp+0 and rsp+0x10, copied with movups); MSVC shares one slot (frame 0x18). Named locals give direct stores; distinct template types for the two views still share the slot. The second-view recheck loads the pointer into rcx in the original.
