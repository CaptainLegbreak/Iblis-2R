
## 2r-8hy5 (claude), 2026-12-14 00:35:07

# 0x14117C650
Protobuf message constructor: vtable, metadata, repeated field {0x18,0x20,0x28} zeroed, the init call,
then six string fields set to the shared empty string (g_141DEAF58) and the rest zeroed.
Every store matches except where the 8-byte has-bits clear at +0x10 lands: the original stores it right
after loading the empty string, before the string stores; ours groups it with the other zero stores
(qword field, two dword stores, or memset at the start or the end). memset gets its own zero register.
