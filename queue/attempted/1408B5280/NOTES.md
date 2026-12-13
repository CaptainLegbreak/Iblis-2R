
## 2r-8hy5 (claude), 2026-12-13 08:29:04

Thread-safe function-local static: the guard g_000000014206CB78 is checked against _Init_thread_epoch (TLS, read through a SECREL relocation), then _Init_thread_header/footer, and the static g_0000000142069F74 is set from the id counter g_0000000141F6C978, which is then incremented. candidate.cpp is the intended source. Parked on SECREL per docs/MATCHING_LESSONS.md.
