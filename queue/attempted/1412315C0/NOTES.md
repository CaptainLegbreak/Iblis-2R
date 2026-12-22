
## 2r-8hy5 (claude), 2026-12-22 04:29:20Z

# 0x1412315C0 (chat 2r-8hy5)

Map (candidate.cpp): a local protobuf message (vtable g_1417DB5C8: unknown fields +8 destroyed by 0x140A7CCF0,
_has_bits_[1] + _cached_size_ at +0x10 (the array gives the /GS cookie), three owned sub-messages +0x18/+0x20/+0x28
deleted unless it is the default instance g_141E0FDC8). Calls g_141EBC5B8->slot5(this->+8, this->+0xC, req->+0,
req->+0x18, &reply); on true, the stored callback at this+0x10 (tagged pointer, byte test) gets slot1(&reply).

With `// iblis: std:c++17` (or an explicit vtable function pointer) everything matches in shape (call r10, the /GS
frame, the destructor) except the early part: the original stores &reply into the 6th-argument slot FIRST (lea r8,
then the zero register is eax), ours stores it after the constructor's stores (zero in ecx). C++14 gives the early
store but `call [r10+0x28]`. Not found: a form with both.
