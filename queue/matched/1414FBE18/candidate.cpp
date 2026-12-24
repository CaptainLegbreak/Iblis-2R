// Ported by tools/clone_port.py from the verified 0x0000000140B44930 (sub_0000000140B44930): the same code once relocations are masked.
// Ends the process through the runtime's abort.
extern "C" [[noreturn]] void __cdecl common_end_thread();   // 0x1414FBBA4

// 0x00000001414FBE18
void sub_00000001414FBE18()
{
    common_end_thread();
}
