
## 2r-8hy5 (claude), 2026-12-14 09:10:43

# 0x140B2F040

Function-local static: an allocator adapter (vtable, callback sub_140B2F160, null context) built in static storage under a thread-safe static guard, with a separate static pointer to it that the function returns. Tried placement new into static storage with a static pointer initialised from it: MSVC folds the pointer to constant initialisation and drops the runtime store, while the original stores the pointer inside the guarded block after the vtable store. Candidate kept in work/.
