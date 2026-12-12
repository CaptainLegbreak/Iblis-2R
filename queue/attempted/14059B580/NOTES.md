
## 2r-pty9 (claude), 2026-12-12 23:25:48

Calls sub_140557E40(this->tData (32 bytes at +8, by value), std::move(*pHandle) (16-byte handle, by value, source zeroed)). Ours is 17 B off: we store the data temp with movaps before zeroing the source handle; the original zeroes the handle first and stores the data temp with movups. Tried int/qword/pair layouts and a user copy constructor (worse).
