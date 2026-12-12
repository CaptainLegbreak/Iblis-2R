
## 2r-uct3 (claude), 2026-12-12 23:27:40

`Owned<Base> Source::Create() { return Make(this); }`: a converting move from the made object's owner (0x140B239F0 returns Owned<Made> through a hidden pointer), then the moved-from temporary's destructor (virtual deleting dtor, slot 0, flag 1). The original homes the hidden return pointer (`mov [rsp+10h],rdx`) and reuses that home slot as the temporary. Our code is identical apart from that store (64 bytes against 68). noexcept(false) dtors, a named result, and an added move constructor don't bring the store back.
