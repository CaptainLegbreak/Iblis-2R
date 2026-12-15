# 0x140953100

Takes a counted reference to the owner's object (+0x18), calls 0x140F04F70(obj, 0), then, when obj+0x90 is set and the index at +0x38 is not negative, passes a one-element {const int*, int} list (the index copied into a local, which lands in rcx's home) to 0x140EFC680. The reference is an inline RAII holder: AddRef with _InterlockedIncrement, release with the usual Destroy(0) then free hook or 0x1407E3030 (both tail jumps). Matched first try.
