// Runs the one-time initialiser 0x1412A6380 through InitOnceExecuteOnce, then calls 0x1412A3C00 twice. Written from
// the disassembly.

extern "C" __declspec(dllimport) int __stdcall InitOnceExecuteOnce(void* pInitOnce, int (__stdcall* pfInit)(void*, void*, void**), void* pParameter, void** ppContext);
int __stdcall sub_00000001412A6380(void* pInitOnce, void* pParameter, void** ppContext);   // 0x00000001412A6380
// iblis: differs InitOnceExecuteOnce passes it as its PINIT_ONCE_FN (init-once, parameter, context); the verified definition reads only its first argument
extern void* g_00000001435B3010;   // 0x00000001435B3010
void sub_00000001412A3C00();   // 0x00000001412A3C00

// 0x00000001412A63A0
void sub_00000001412A63A0()
{
    InitOnceExecuteOnce(&g_00000001435B3010, sub_00000001412A6380, nullptr, nullptr);
    sub_00000001412A3C00();
    sub_00000001412A3C00();
}
