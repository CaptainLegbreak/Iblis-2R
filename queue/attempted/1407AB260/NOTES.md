
## 2r-pty9 (claude), 2026-12-19 23:14:25

# 0x00000001407AB260

IPv6 text-to-bytes parser (inet_pton6 shape): leading "::" check, upper-cases each char, hex digits with a 4-digit and 0xFFFF limit, ':' groups with "::" compression (colonp), trailing dotted IPv4 handed to sub_00000001407AB1C0(curtok, tp), then the usual shift of the compressed tail to the end of the 16-byte buffer and memcpy to dst. Returns 1/0.

Best candidate is logically the same (529 vs 479 bytes) and every check, constant and branch is there. The difference is loop shape: our compiler reuses the `*src == 0` load from the ':' path and so preloads the next char at every back edge (four extra movzx), uses cmova for the upper-casing instead of `ja; add ecx,-0x20`, and needs r15, giving a 6-register frame instead of 5. The original loads `*src` only at the loop top. A `while ((ch = ToUpper(*src++)) != 0)` form with an inline helper gives the same 529 bytes.
