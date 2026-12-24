// The gamma panel's apply: stores the chosen gamma in the settings, moves the HD gamma slider to it, then asks the
// panel manager to unload the gamma calibration panel.
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140093760();   // 0x0000000140093760
void sub_00000001407B3040(void* pObject, int nValue);   // 0x00000001407B3040
// iblis: differs every caller passes the full 32-bit value in edx
struct EnumType_0000000140122310
{
    char aUnknown000[0x10];
    EnumType_0000000140122310* pBase;       // 0x10
};
EnumType_0000000140122310* sub_0000000140646280();   // 0x0000000140646280
struct Widget
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10();
    virtual EnumType_0000000140122310* GetType();   // slot 11 (+0x58)
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
struct ScrollController_140646BB0;
void sub_0000000140646BB0(ScrollController_140646BB0* pThis, int nValue, bool bManual, bool bNotify);   // 0x0000000140646BB0

unsigned long long sub_000000014005FAB0(const char*, unsigned long long); // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*, const void*, unsigned long long); // 0x00000001405E7EA0
struct Message_140C8AD10 { unsigned long long target, action; void* data; bool flag; };
struct UI { void** table; };
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

inline bool IsA_140C8AD10(Widget* pWidget, EnumType_0000000140122310* pWanted)
{
    for (EnumType_0000000140122310* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

struct GammaPanel_140C8AD10 : Widget
{
    char aUnk008[0x1E0 - 0x08];
    int nGamma;                             // 0x1E8

    void sub_0000000140C8AD10();
};

// 0x0000000140C8AD10
void GammaPanel_140C8AD10::sub_0000000140C8AD10()
{
    sub_00000001407B3040(sub_0000000140093760(), nGamma);
    Widget* pSlider = UI_FindDescendantByName(this, "GammaHD");
    if (pSlider && IsA_140C8AD10(pSlider, sub_0000000140646280()))
        sub_0000000140646BB0(reinterpret_cast<ScrollController_140646BB0*>(pSlider), nGamma, true, true);
    auto action = sub_000000014005FAB0("nloadPanel", 0xaf64084c86023750ull);
    auto target = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
    Message_140C8AD10 m;
    m.data = nullptr;
    m.flag = true;
    m.target = target;
    m.action = action;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&m), "GammaCalibrationPanel", 0x16);
    m.flag = true;
    if (g_0000000141E076A8)
    {
        using Dispatch = void(*)(UI*, Message_140C8AD10*);
        reinterpret_cast<Dispatch>(g_0000000141E076A8->table[4])(g_0000000141E076A8, &m);
    }
    if (m.data)
    {
        using Free = void(*)(void*, void*);
        auto a = reinterpret_cast<void***>((char*)&g_0000000141998D18);
        reinterpret_cast<Free>((*a)[4])(a, m.data);
    }
}
