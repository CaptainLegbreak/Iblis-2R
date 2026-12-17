
## 2r-lanes0709-esk (esk), 2026-12-17 03:05:51

Recovered space-padded four-byte key conversion and version-specific sorted table lookup. Nested explicit byte stores produce exact shape after dropped assert setup; restored candidate has only TEST EAX,EAX vs native TEST AL,AL at +0x58 (one byte). int/unsigned last retains EAX but full-width test; char last or byte-tested int lets allocator use ECX and moves incoming version to R9, adding seven bytes. Loop is 175 normalized, memset generates 64-bit fill constants and198. All table/callee declarations canonical; no synthetic instructions or compiler flags. Two incidental missing-brace compile failures corrected. Narrow value model source is reconstruction, not proven original spelling.
