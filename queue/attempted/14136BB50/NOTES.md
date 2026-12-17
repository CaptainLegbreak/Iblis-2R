
## 2r-mkh0 (esk), 2026-12-16 20:39:07

Reverse block-array cleanup. Eight source experiments: ordinary size decrement, volatile member, volatile store/local counter, compiler barrier, inline Clear method, and reload ordering. Best 156 bytes / 20 differing bytes; first divergence +0x11. Original saves owner in RBX then consumes initial size in RCX, LEA decrement and copy/test; ours loads RAX before saving owner and reloads count after barrier. Later deallocation suffix matches. Plain loop collapses per-element stores. Volatile whole member is 172 bytes. Best labelled barrier approximation retained; original element/iterator destruction context needed. Compatibility provenance: guarded documented original image; recovered pages excluded.
