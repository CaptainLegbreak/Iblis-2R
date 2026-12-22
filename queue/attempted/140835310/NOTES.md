
## 2r-cl07 (claude), 2026-12-22 04:31:42Z

Best try (candidate, same size, 45 bytes differ): swap of two 0xC0-byte entries (name string moved with 0x1402A5050 / 0x140088E90 as in 0x140575A80, float at 0xB8, bool at 0xBC) through a moved temporary.
- Left: the original loads the float and the bool before storing either when moving into and out of the temporary; ours stores the float first. Locals for both fields in the move constructor make MSVC load the bool first instead; copying them as one struct makes an 8-byte copy (200 bytes).
