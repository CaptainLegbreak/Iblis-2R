// Aborts the process (calls the runtime's abort, which does not return).

extern "C" [[noreturn]] void __cdecl abort();

// 0x0000000141219910
void sub_0000000141219910()
{
    abort();
}
