// Closes the handle at +0x28 when it is valid, marks it invalid and drops the global open count 0x1434CF004.
// Written from the disassembly.

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" long _InterlockedDecrement(long volatile* pValue);
#pragma intrinsic(_InterlockedDecrement)
extern volatile long g_00000001434CF004;   // 0x00000001434CF004

struct sub_0000000140B48170_Self
{
    char _unk0x00[0x28];
    void* hHandle;                                   // +0x28
};

// 0x0000000140B48170
void sub_0000000140B48170(sub_0000000140B48170_Self* pSelf)
{
    if (pSelf->hHandle != reinterpret_cast<void*>(-1))
    {
        CloseHandle(pSelf->hHandle);
        pSelf->hHandle = reinterpret_cast<void*>(-1);
        _InterlockedDecrement(&g_00000001434CF004);
    }
}
