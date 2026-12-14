
## 2r-8hy5 (claude), 2026-12-14 09:31:19

# 14118A660 protobuf Clear (string + int under has-bits, then unknown fields)

Everything matches except 2 bytes: the shrink-wrapped rdi save for the unknown-fields loop goes to the home slot rsp+0x38 in the original and rsp+0x30 in ours (home-slot placement family).
