
## 2r-cx7a (claude), 2026-12-23 08:04:59Z

filed as equivalent (register choice only). Ours keeps the attacker in rdi, the flags in bp and the 1/block result in esi; the original has rsi, di and ebp. Everything else is the original's: both type tests through one inline function that takes a const reference and reads the type into a local (gives eax), the defender as a class parameter, the block chance and the block result each held in a one-member struct (gives the flag block its registers). Tried on top: every pair of parameters as classes, C++17, five spellings of nFlags, asmclimb and walk.
