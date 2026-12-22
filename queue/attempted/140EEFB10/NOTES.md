
## 2r-8hy5 (claude), 2026-12-22 05:19:42Z

# 140EEFB10 (2r-8hy5)

One step of a ping-pong merge sort over 16-byte entries keyed by the first qword (unsigned): buffers are two
pointers 8-aligned inside this+0x98; job fields pass/start/left/right at +0x70/+0x74/+0x7C/+0x80; source =
buffers[pass & 1], dest = buffers[(pass - 1) & 1] + start. Ties take the right run.

candidate.cpp gets the merge loop exactly (bool pick, `*pDest = b ? *p1 : *p2`, cmovb). Left: the original saves
rbp/rsi too (4 saves) and keeps the copy-rest loops unthreaded (copy1 falls into the copy2 test); ours threads
the copy1 exit straight to the return. Tried: for/while shapes, a shared inline copy helper, pointer
computation order.
