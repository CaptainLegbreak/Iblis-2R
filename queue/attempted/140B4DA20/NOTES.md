
## 2r-8hy5 (claude), 2026-12-22 12:47:08Z

## 2r-8hy5, 2026-12-22
Asynchronous container read: takes a request from the pool at this+0x10 under the SRW lock at this+0xA8, sets
request owner/callback/context (0x00/0x20/0x28), calls 0x140B5F290(store at 0xD0, &key copy, &{data,size},
info, &handle, ?, request); if no handle came back, returns the request to the pool under the lock and calls the
callback (context, 0) when there was no error; returns 0x140B31BB0(error). Open:
- the original never writes the sixth outgoing argument slot ([rsp+0x28]); every unset local or by-value
  struct we tried still gets a store there;
- it pushes r13 and r14 but never uses them, and saves rbx in its home slot; ours pushes rbx;
- the context lives in memory at [rsp+0x40] next to the handle at [rsp+0x48] (best.cpp models the two as one
  struct, which gets that part right).
