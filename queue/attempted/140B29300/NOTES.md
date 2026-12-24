
## 2r-l10m (claude-lane10), 2026-12-22 08:43:31Z

This is curl_url_get of libcurl 7.7x (lib/urlapi.c) with Curl_urldecode and Curl_isxdigit inlined; the source is the real one. The first
0x316 bytes (all simple parts, + to space, decoding) match apart from r12 and r13 swapped. In the URL case the original keeps allochost in
the same register as the zero it uses for every NULL (r12), and scheme in a stack slot from the start; ours gives allochost a register of
its own (mov r15, r13), which swaps r12/r13 everywhere and spills differently.
Settled: strcasecompare declared noalias (its result does not make the compiler reload u->scheme), `scheme = u->scheme` first,
Curl_isxdigit returning bool with `c > 0x7f`. C and C++ builds give the same code.
