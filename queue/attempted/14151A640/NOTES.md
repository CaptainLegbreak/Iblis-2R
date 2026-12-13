
## 2r-fr7q (claude), 2026-12-13 07:12:59

Protobuf-style message ctor (string member, sub_140713320 registration, then three fields). Everything matches
except the tail order: original loads g_141DEAF58 first, then stores +0x30 = 0, then +0x38 = the loaded value.
Source order p30 = 0; p38 = g gives store30 before the load; a local loaded first gives store38 before store30.
Tried a derived class with init list and body, and both orders.
