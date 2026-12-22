
## 2r-cl07 (claude), 2026-12-22 03:59:16Z

Best try (candidate): the 0x1412287F0 sender with a reply that owns a sub-message (deleted unless the reply is the default instance at 0x141E104D0), Request returning bool, and Invoke(&reply). Calling Request through a loaded function pointer (a C-style vtable struct, pfn read into a local) gives the original's `mov r10, [rax+0x28]; call r10`.
- Left (+0x24): the original computes &reply into r8 and stores it as the stack argument first, then the reply's zero stores, and stores the vtable after the 0x08 and 0x20 stores; ours stores the vtable first and the reply pointer last.
- Tried without luck: a reply pointer local, slot read inline or from the global, vtable store moved in the constructor body (two orders), a message base class with the metadata.
141223350 is the same function with vtable 0x1417F2AE0 and default instance 0x141E104C8.
