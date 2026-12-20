// Ported by tools/clone_port.py from the verified 0x0000000140BBEC40 (sub_0000000140BBEC40): the same code once relocations are masked.
// Ends the process through the runtime's abort.
extern "C" [[noreturn]] void __cdecl common_end_thread();   // 0x14158A2C4

// 0x000000014158A538
void sub_000000014158A538()
{
    common_end_thread();
}
