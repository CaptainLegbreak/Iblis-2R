
## 2r-8hy5 (claude), 2026-12-13 07:39:55

Thread-safe function-local static: the guard g_0000000141F6D058 is checked against _Init_thread_epoch (TLS, read through a SECREL relocation), then _Init_thread_header/footer, and the static g_0000000141F6D028 is set from the id counter g_0000000141F6C978, which is then incremented. candidate.cpp is the intended source. Parked on SECREL per docs/MATCHING_LESSONS.md: the guard and static addresses are placed by the compiler, so the source can only be checked once match.py handles SECREL and static placement.
