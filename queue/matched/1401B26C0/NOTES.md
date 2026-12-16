# 0x1401B26C0

Move assignment of the 0x28-byte element that 0x1401B1C30 destroys ({object, ref count, 0x18-byte payload}). The shared pointer is moved the std::shared_ptr way: `{ SharedPtr tmp(std::move(other.ptr)); tmp.swap(this->ptr); }`, with the temporary's destructor releasing the old reference (uses == 1 → Destroy; then `long n = xadd(weaks, -1); if (n - 1 == 0) DeleteThis()`). The braces matter: without them the release runs after the payload copy. Hand-written loads/stores (take, store, release the old) swap rax and r8 on the two source loads.
