
## 2r-l7c7 (claude-cloud7), 2026-12-20 00:57:39

# 0x140BAC1F0 notes (lane 7, 2r-l7c7)

libcurl lib/base64.c Curl_base64_decode (7.4x-7.6x form, with decodeQuantum inlined), curl allocator pointers
gpfn_0000000141998558 / gpfn_0000000141997548, alphabet as a static string. Returns 0 / 27 / 61 (CURLcode).

Best source (candidate.cpp) is 12 bytes off, all in the prologue: the original zeroes r9 (length) before
`*outptr = 0` and r10 (padding) before `*outlen = 0`; ours emits each store first. The tail needs
`*outlen = rawlen;` before `*outptr = newstr;` (done). Tried all 24 orders of the four initial statements and
three declaration orders. The original is a C file; compiling as C (if the tree ever supports .c units) may be
what changes the scheduling.
