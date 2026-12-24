
## 2r-l35k (claude), 2026-12-24 03:16:05Z

## 2r-l35k, 2026-12-24
- UNITS_GetClient written with a local (`D2ClientStrc* pClient = nullptr; if (pUnit && pUnit->dwUnitType == 0) pClient = ...; return pClient;`)
  brings it from 435 to 419 B (416 with the dropped setup stripped). What is left around the durability update: the original keeps the
  max durability in esi and the client in rbp (ours the other way), saves rsi before the first call, and threads only the null-unit case
  (a second copy of the 0x14020E5D0 call), while a non-player unit sets the client to 0 from r15 and tests it.
- Tried for that: the test as a ternary, nested ifs, early returns, the local inside `if (pUnit)`; none threads the way the original does.
