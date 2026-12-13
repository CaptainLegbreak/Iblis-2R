
## 2r-8hy5 (claude), 2026-12-13 23:50:04

0x141292A20: same protobuf Clear() family as 0x1412BAE50 (see its NOTES.md): the unknown-field loop matches with a local re-read after each call, but the original's saved register sits in rdx's home slot, which no source form tried so far reproduces.
