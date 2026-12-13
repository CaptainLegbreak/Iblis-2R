
## 2r-8hy5 (claude), 2026-12-13 07:50:23

Thread-safe function-local static: the guard g_0000000141F6DDD0 is checked against _Init_thread_epoch (TLS, read through a SECREL relocation), then _Init_thread_header/footer, and the static g_0000000141F6DF50 is set from the id counter g_0000000141F6C978, which is then incremented. candidate.cpp is the intended source. Parked on SECREL per docs/MATCHING_LESSONS.md.
