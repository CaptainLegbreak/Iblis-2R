
## 2r-mkh0 (esk), 2026-12-17 01:47:21

Authenticated documented original-image runner, recovered pages excluded. Pointer-buffer copy baseline144/160 B. Resize prefix exact; compiler removes native second count test after resize and loop aligns16 earlier. Explicit byte-offset countdown preserves reloads but temporary source value gives RCX/value instead of native RAX/value. Ordinary inline CopyPointers plus direct assignment remains144 B; native extra guard/IR scheduling needs actual array Resize/assignment boundary. Do not repeat equivalent offset spells.
