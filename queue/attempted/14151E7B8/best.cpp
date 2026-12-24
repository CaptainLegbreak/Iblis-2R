// Body of a C++ exception-handling unwind funclet in the runtime: drops the thread's processing count.

struct Ptd { unsigned char pad0[0x30]; int nProcessingThrow; };
extern "C" Ptd* __vcrt_getptd();

// 0x000000014151E7B8
void sub_000000014151E7B8()
{
    if (__vcrt_getptd()->nProcessingThrow > 0) --__vcrt_getptd()->nProcessingThrow;
}
