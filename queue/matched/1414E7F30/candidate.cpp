void __cdecl common_exit(int nReturnCode, int nCleanup, int nReturnMode);   // 0x00000001414E7DB4

// 0x00000001414E7F30
extern "C" void __cdecl _cexit()
{
    common_exit(0, 0, 1);
}
