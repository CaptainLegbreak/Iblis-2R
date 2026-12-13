
## 2r-8hy5 (claude), 2026-12-13 23:49:48

0x141298670: same protobuf Clear() family as 0x1412BAE50 (see its NOTES.md): the unknown-field loop matches with a local re-read after each call, but the original's saved register sits in rdx's home slot, which no source form tried so far reproduces.
