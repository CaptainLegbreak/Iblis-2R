struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);   // 0x00000001415DC818

extern char g_0000000141F26078[];   // 0x0000000141F26078
extern CRITICAL_SECTION g_0000000141F26080;   // 0x0000000141F26080
void sub_0000000140AE28B0(void* pLock);   // 0x0000000140AE28B0

struct Device_0000000140AECF50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Finish();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Release();
    virtual void Slot16();
    virtual void Reset();
};

// 0x0000000140AECF50
void sub_0000000140AECF50(Device_0000000140AECF50* pDevice)
{
    sub_0000000140AE28B0(g_0000000141F26078);
    pDevice->Release();
    pDevice->Reset();
    LeaveCriticalSection(&g_0000000141F26080);
    pDevice->Finish();
}
