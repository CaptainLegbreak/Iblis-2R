
## 2r-mkh0 (esk), 2026-12-16 18:57:32

Compatibility: documented original image through guarded runner;105 recovered pages excluded.

Best155 bytes/9 differing bytes. Natural class constructor clears scalar prefix, points offset60 at inline Tail80, constructs2 verified eight-byte member objects at68/70, then clears78 and Tail80/88. All stores, loop, frame, instruction widths and ordering match; register roles differ: original keeps this in RSI and constructor-loop count in RBX, ours reverses RBX/RSI. Differences begin+25 and follow those roles through loop and epilogue.

9 fresh compiles: normal member initializer + inline Tail ctor; C++17 unchanged; Tail assignments in its ctor or inline Initialize unchanged; aggregate/value array tail157B; explicit final body stores158B; explicit placement construction and pointer return165B; meaningful prefix base ctor unchanged155B/9diff. Retained simplest natural ctor, avoiding useless changes. Need actual surrounding member class constructor source to resolve allocation rather than more flat spelling probes. Verified eight-byte constructor1407E3970 reused with canonical class name/signature.
