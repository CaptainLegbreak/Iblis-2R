
## 2r-8hy5 (claude), 2026-12-21 00:10:09

# 1414D06E0 PKCS#1 v1.5 signature block, little-endian (2r-8hy5)
(hash32, unused, prefix, nPrefix, out, nOut): false if nPrefix+0x23 > nOut; out = reversed hash (32), reversed prefix,
00, FF * (nOut - nPrefix - 0x23), 01, 00; returns (p - out + 1) == nOut. The original runs the 32-byte reverse as a
loop unrolled by 2 (index 0..0x20 step 2); our compiler fully unrolls it (373 bytes) or, with a pointer loop, keeps it
rolled (178). Tried index up/down, int, pointer forms. Looks like PGO-limited unrolling.
