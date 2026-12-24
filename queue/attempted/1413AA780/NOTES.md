
## 2r-l4k9 (claude-cloud-l4), 2026-12-21 23:21:39Z

TLS backend Init: fails when a backend exists (+8); kind 0 or 2 creates one with 0x1413AB190(&result, config,
&version) (returned through memory, so the pointer type has a user constructor); kind 1 logs "OpenSSL solution not
available" on channel cross_ssl when version is 1..4; then replaces the backend (old one deleted through its virtual
destructor with flag 1), stores config+0x40 at +0x10 and returns whether a backend exists.

best.cpp is 199 bytes against 196. Left: block layout of the switch (the original falls through into the create
path and sends the log and default cases back with `xor eax, eax; jmp`) and the create path reading the result
slot directly (`mov rax, [rsp+0x40]`) rather than through the returned pointer. Tried: named temporaries, a
unique-pointer type with move assignment or Release/Reset (adds destructor code), an inline factory.
