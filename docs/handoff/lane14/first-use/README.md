# Functions that set something up on first use (hand-written guard), lane 14
Not submitted, close:
- 140544FD0: bytes equal, but only with the object declared by its full type; its destructor's unit records it as `Buffer`
  (its first member), and with that type the stores past it come out differently. Ruled out by the coordinator, 08:50 UTC Dec 23.
- 1406DB100 (232): one `movdqa [slot], xmm1` stands one instruction later than in the original. Everything else equal.
- 140324790 and six look-alikes (140324AE0 1403240D0 140324430 140324E30 140325190 1413730A0; rx.py writes all seven):
  only `mov rbx,[rdi]` (the old count) is loaded three instructions too early in the shared pointer's move assignment.
- 140FA3050 140FA3100 140FA31B0 140FB9CE0 (PopcornFX setters): right code, but the `_tls_index` load falls between two parameter copies,
  so the tool's fold leaves the registers of the guard read different.
Useful forms: a callable's tag inside its zeroed words (`unsigned long long aWords[5]; F() : aWords{} { aWords[0] = 1; }`), pointer
members instead of __m128i for two zero registers, `pData = aLocal; nCapacity = ...; nSize = 0;` for local-storage headers.
