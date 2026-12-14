
## 2r-8hy5 (claude), 2026-12-14 02:06:16

# 0x14151D090 released

Protobuf message constructor: vtable 0x141820E88, an empty inline string at +8, the GetEmptyString once-call 0x140713320, then string pointers at +0x38/+0x40/+0x48/+0x50/+0x68 set to the shared empty string (g_141DEAF58, loaded once into a local) and the rest cleared.
Every instruction matches except the placement of the qword zero store at +0x30. The original emits it right after the empty-string load and before the +0x38 store; our compiler groups it with the other zero stores after +0x68. Moving the statement, splitting it into two ints, or a const global doesn't change that.
