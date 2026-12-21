
## 2r-8hy5 (claude), 2026-12-21 02:43:51Z

# 141203150
Message::New() for the message class of matched 1411FE540 (same class, ctor and operator new copied from it).
Remaining 11 bytes: the original loads the empty string into rax and moves this into rax after the 0x10 store;
ours uses rcx for the empty string and moves rax earlier. Tried member/free form, store order in SharedCtor.
