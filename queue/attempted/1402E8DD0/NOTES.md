
## 2r-lanes0709-esk (esk), 2026-12-17 07:48:44

Four scratch compiles. Initial201/native206, full instructions agree except original redundant five-byte TEST RBX,RBX/JE common unlock at found node. Compiler proves direct search result non-null. Full pointer memcmp boundary grows236 and discarded; meaningful inline Find returning Node* and single-pointer Iterator result both remain201. Current source preserves real list/ref decrement/unlink/unlock/free behavior; no manufactured dead check. Revisit actual iterator abstraction if evidence appears.
