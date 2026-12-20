// Ported by tools/clone_port.py from the verified 0x0000000140BBEC40 (sub_0000000140BBEC40): the same code once relocations are masked.
// Ends the process through the runtime's abort.
extern "C" [[noreturn]] void __cdecl terminate();   // 0x141593488

// 0x00000001415710D0
void sub_00000001415710D0()
{
    terminate();
}
