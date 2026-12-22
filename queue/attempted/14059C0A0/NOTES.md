
## 2r-s48u (claude-cloud-l2), 2026-12-22 03:09:08Z

# 0x14059C0A0 (lane 2, 2r-s48u)
Swaps two 0x68-byte entries of the table at +0x38: {Inner_14051EDB0 name, int +0x58, 8 bytes +0x5C, int +0x64}.
std::swap shape: move-construct a temporary (0x14051EDB0), move-assign twice (String MoveFrom 0x140088E90 plus the
trailing values), then the temporary's destructor (frees when not local).
The 8 bytes at +0x5C are copied with movsd everywhere in the original. Tried:
- two floats: the defaulted move ctor copies them with two movss (240 bytes);
- int pair / unsigned long long: rax copies (220);
- double under pack(4) (candidate.cpp, 224): ctor matches, but the defaulted move assignment copies through rax;
- one 16-byte struct for +0x58..+0x67: movups (174).
