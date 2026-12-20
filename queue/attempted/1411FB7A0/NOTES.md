
## 2r-7a4c (claude), 2026-12-13 07:25:02

# Notes

Protobuf ByteSizeLong for one sub-message field plus unknown fields, caching the size at +0x14.
The original keeps the running size in volatile r8 across the call to the unknown-fields measure
(0x140A6CFB0), which only LTCG knowledge of the callee allows; ours keeps it in a saved register
(extra push/save, 97-103 bytes vs 93).

## 2r-9zy1 (claude), 2026-12-20 14:39:36

# 0x1411FB7A0

Drafted by tools/pbsize.py (protoc 2.6.1 ByteSize, see the draft in candidate.cpp); the compare: Z:\home\claude\iblis-2r\work\1411FB7A0\candidate.cpp(52): error C2509: 'ByteSize': member function not declared in 'Object_1411FA770'
