
## 2r-7a4c (claude), 2026-12-22 09:41:55Z

# 1400D1B10 try a unit step with a saved path value (restore on failure), else the plain step

best.cpp (candidate.cpp) is right apart from one stack slot: the int out value passed to 1400D18B0 sits in the home area in our build (rsp+0x40 of a 0x20 frame, `mov dword [rsp+64], 0`), while the original gives it its own slot (rsp+0x20 of a 0x30 frame, zeroed through eax). That moves rbx's save slot too (orig [rsp+24]).
Same pattern as 14016B530: a small address-taken local lands in the home area here, and any 12- or 16-byte local brings in a /GS cookie the original lacks. Tried int, {int, short}, long long, {int, int}, {int, int, int} (cookie), {int, int, long long} (cookie).
