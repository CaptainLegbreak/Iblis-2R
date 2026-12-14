
## 2r-8hy5 (claude), 2026-12-14 14:40:41

141113210: destroys the member at 0x60 (vtable g_17E4400, two member dtors, base vtable g_176C5F0), then the tagged slot at 0x38 and the buffer at 0x08 (as 14134C2F0). Only difference is store scheduling: the original stores the base vtable before testing the slot flag; MSVC moves the test above the store. Tried a volatile vtable member.
