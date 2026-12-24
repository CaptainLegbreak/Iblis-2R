extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();

extern unsigned int g_0000000141D25914;   // 0x0000000141D25914

// 0x0000000140034090
// Stands for the dynamic initializer (??__E) of g_0000000141D25914.
void sub_0000000140034090()
{
    g_0000000141D25914 = static_cast<unsigned int>(GetTickCount64());
}
