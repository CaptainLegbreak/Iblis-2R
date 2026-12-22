
## 2r-8hy5 (claude), 2026-12-22 05:12:34Z

# 1413881D0 (2r-8hy5)

candidate.cpp is 12 bytes from equal. Handler(this, sender, const bool*): on true sets owner+0x88,
calls the notifier at owner+0x58 slot 2, then asks the service (owner+0x48, slot 5) with
(owner+0x118, owner+0x108, callable{vtable 141800E00, owner}); on false calls 141386F30 if
owner+0x88 is set, else shows message id 0x500000009 with string 1415F6C40.

Keys found: no `eh:sc` (the "both handlers" flag is the /GS handler; no unwind states), a 0x28-byte
char buffer for the callable gives the cookie and frame, the callable destroyed by hand, built by
placement new inside the call under std:c++17, message id packed in one 64-bit value.
Left: the capture store and the owner+0x108 load are swapped. Tried: ctor store order, member
struct stores, a service local, without C++17.
