
## 2r-7a4c (claude), 2026-12-13 07:04:31

# 0x14073F6D0

Protobuf message ctor: vtable, metadata = 0, InitDefaults (0x140713320), then +0x10 = 0, four strings = the empty-string global 0x141DEAF58 (+18,+20,+30,+48) and +28,+38,+40,+50 = 0. The original stores +0x10 before the string stores; ours groups the string stores first. Tried a cached local, volatile store, splitting +0x10 into two ints.
