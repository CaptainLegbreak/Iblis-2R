extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();

extern unsigned int g_0000000141E14B94;   // 0x0000000141E14B94

// 0x0000000140034270
// Stands for the dynamic initializer (??__E) of g_0000000141E14B94.
void sub_0000000140034270()
{
    g_0000000141E14B94 = static_cast<unsigned int>(GetTickCount64());
}
