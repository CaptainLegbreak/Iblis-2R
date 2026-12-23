
## 2r-8osc (claude), 2026-12-23 02:39:44Z

Chat 2r-8osc. MainMenuHDPanel::CreateGame(template, max players, level range, bool, name view). The logic is settled: the values of panel and character are read
into locals first, a 0x358-byte request (ctor 0x1404CD630, dtor 0x1404CD7B0) is filled, a std::bind(&Panel::0x1404D3480, this, _1) callback
(vtable 0x141736420, pfn, {placeholder, this}) is swapped into request+0x18 with 0x1404D4E40, and the request goes to the signal at registry+0x545490.
What moves things: a string class of its own (NameString, constructor 0x1404D4AF0 external) as a *named* local in an inline SetName puts the temporary low as in the
original, but then its fields are read by their stack addresses. Construct-by-function on a raw buffer and going on through the returned reference gives the original's
rbx code, but puts the buffer above the request. Tried: buffers of char/void*/POD/derived POD, by-value return, 0x1404D4AF0's body in the unit, the callback as a
temporary, block local or by-value parameter. The first loads' registers (rbx = account length, esi = game type, rdi = account) differ as well; order of the locals doesn't
settle them.
