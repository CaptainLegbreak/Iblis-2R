
## 2r-pty9 (claude), 2026-12-22 03:58:44Z

# 0x1404EDC90

Key lookup across nine item groups; items of type 0x32 resolve through the 41-entry table, and the 0xE8D placeholder value resolves through the same table.

Best candidate (candidate.cpp) is 319 bytes against 332. Structure and logic match. The remaining difference is block layout: the original tests type 0x32 first and puts the table path out of line, falls through to the direct type == key test, and puts the 0xE8D resolve out of line in both paths. Inverting the test (v2, 347 bytes), merging the two returns with continue (v3, 279 bytes) and reading the value once with an early return (v4, 278 bytes) all moved further away. Worth trying: keeping the table bounds check inside the resolve helper for the 0xE8D case, or a separate helper per path.
