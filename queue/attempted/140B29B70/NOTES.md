
## 2r-8hy5 (claude), 2026-12-14 12:50:32

140B29B70: scalar deleting destructor (vtable 0x141776D98, frees the owned buffer, on flag 1 frees itself through the
lazily set default allocator 0x141F2E780/0x141F2E6B8). The original carries __CxxFrameHandler4 unwind data; the
project flags do not enable /EH. Candidate in work/ is a close first attempt (1 byte longer).
