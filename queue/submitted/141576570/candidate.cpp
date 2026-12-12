void __cdecl common_exit(int nReturnCode, int nCleanup, int nReturnMode);   // 0x00000001415763F4

// 0x0000000141576570
extern "C" void __cdecl _cexit()
{
    common_exit(0, 0, 1);
}
