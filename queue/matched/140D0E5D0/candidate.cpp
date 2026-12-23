// The gamma panel's apply: stores the chosen gamma in the settings, moves the HD gamma slider to it, then asks the
// panel manager to unload the gamma calibration panel.
struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001400A4060();   // 0x00000001400A4060
void sub_0000000140824160(void* pObject, int nValue);   // 0x0000000140824160
// iblis: differs every caller passes the full 32-bit value in edx
struct EnumType_000000014014D5A0
{
    char aUnknown000[0x10];
    EnumType_000000014014D5A0* pBase;       // 0x10
};
EnumType_000000014014D5A0* sub_00000001406B5A30();   // 0x00000001406B5A30
struct Widget
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10();
    virtual EnumType_000000014014D5A0* GetType();   // slot 11 (+0x58)
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
struct ScrollController_1406B6360;
void sub_00000001406B6360(ScrollController_1406B6360* pThis, int nValue, bool bManual, bool bNotify);   // 0x00000001406B6360

unsigned long long sub_00000001400649B0(const char*, unsigned long long); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*, const void*, unsigned long long); // 0x00000001406577E0
struct Message_140D0E5D0 { unsigned long long target, action; void* data; bool flag; };
struct UI { void** table; };
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

inline bool IsA_140D0E5D0(Widget* pWidget, EnumType_000000014014D5A0* pWanted)
{
    for (EnumType_000000014014D5A0* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

struct GammaPanel_140D0E5D0 : Widget
{
    char aUnk008[0x1E8 - 0x08];
    int nGamma;                             // 0x1E8

    void sub_0000000140D0E5D0();
};

// 0x0000000140D0E5D0
void GammaPanel_140D0E5D0::sub_0000000140D0E5D0()
{
    sub_0000000140824160(sub_00000001400A4060(), nGamma);
    Widget* pSlider = UI_FindDescendantByName(this, "GammaHD");
    if (pSlider && IsA_140D0E5D0(pSlider, sub_00000001406B5A30()))
        sub_00000001406B6360(reinterpret_cast<ScrollController_1406B6360*>(pSlider), nGamma, true, true);
    auto action = sub_00000001400649B0("nloadPanel", 0xaf64084c86023750ull);
    auto target = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
    Message_140D0E5D0 m;
    m.data = nullptr;
    m.flag = true;
    m.target = target;
    m.action = action;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m), "GammaCalibrationPanel", 0x16);
    m.flag = true;
    if (g_0000000141EF6910)
    {
        using Dispatch = void(*)(UI*, Message_140D0E5D0*);
        reinterpret_cast<Dispatch>(g_0000000141EF6910->table[4])(g_0000000141EF6910, &m);
    }
    if (m.data)
    {
        using Free = void(*)(void*, void*);
        auto a = reinterpret_cast<void***>((char*)&g_0000000141A87F18);
        reinterpret_cast<Free>((*a)[4])(a, m.data);
    }
}
