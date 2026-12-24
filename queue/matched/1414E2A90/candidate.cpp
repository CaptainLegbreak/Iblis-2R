// Ported by tools/clone_port.py from the verified 0x0000000140B44930 (sub_0000000140B44930): the same code once relocations are masked.
// Ends the process through the runtime's abort.
extern "C" [[noreturn]] void __cdecl terminate();   // 0x141504DC8

// 0x00000001414E2A90
void sub_00000001414E2A90()
{
    terminate();
}
