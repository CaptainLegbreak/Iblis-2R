struct Item_140CB4170
{
    char _unk0x000[0x122];
    unsigned short nType;                              // +0x122
    unsigned char nLevel;                              // +0x124
};
struct Setting_0000000140093760;
struct Object_1407B3040;
struct Owner_1405FED20;
struct IObject_1405FED20;
struct UI
{
    unsigned char reserved[0xD0];
    Owner_1405FED20* group;                            // +0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

Item_140CB4170* sub_000000014047D030();   // 0x000000014047D030
// iblis: differs the function takes no argument; this caller leaves rcx alone
bool sub_0000000140B889E0(unsigned short nType, int nId, unsigned char nLevel);   // 0x0000000140B889E0
void sub_00000001405FED20(IObject_1405FED20* pObject);   // 0x00000001405FED20
void sub_00000001407B3040(Object_1407B3040* pObject, int nInput);   // 0x00000001407B3040
// iblis: differs the same parameters, under the types this unit uses
Setting_0000000140093760* sub_0000000140C2A580();   // 0x0000000140C2A580
Setting_0000000140093760* sub_0000000140C2A6A0();   // 0x0000000140C2A6A0
Setting_0000000140093760* sub_0000000140C2A7D0();   // 0x0000000140C2A7D0
Setting_0000000140093760* sub_0000000140C2A8F0();   // 0x0000000140C2A8F0
Setting_0000000140093760* sub_0000000140C2AA10();   // 0x0000000140C2AA10
Setting_0000000140093760* sub_0000000140C2AB30();   // 0x0000000140C2AB30
Setting_0000000140093760* sub_0000000140C2AC50();   // 0x0000000140C2AC50

struct Widget_140CB2ED0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06();
    virtual void Slot07();                             // 0x38
    char _unk0x008[0x48];
    bool bActive;                                      // +0x50
};

struct Slider_140CB2ED0
{
    char _unk0x0000[0x12CC];
    int nValue;                                        // +0x12CC
    char _unk0x12D0[0x12E4 - 0x12D0];
    int nPending;                                      // +0x12E4
    bool bPending;                                     // +0x12E8

    int GetValue() const { return bPending ? nPending : nValue; }
};

struct Toggle_140CB2ED0
{
    char _unk0x000[0xA88];
    bool bOn;                                          // +0xA88
};

struct Panel_140CB2ED0
{
    char _unk0x000[0x58];
    Widget_140CB2ED0** ppChildren;                     // +0x058
    unsigned long long nChildren;                      // +0x060
    char _unk0x068[0x180 - 0x68];
    int nDifficulty;                                   // +0x180
    char _unk0x184[0x1C0 - 0x184];
    Slider_140CB2ED0* pSlider1C0;                      // +0x1C0
    Slider_140CB2ED0* pSlider1C8;                      // +0x1C8
    Toggle_140CB2ED0* pToggle1D0;                      // +0x1D0
    Toggle_140CB2ED0* pToggle1D8;                      // +0x1D8
    Toggle_140CB2ED0* pToggle1E0;                      // +0x1E0
    Toggle_140CB2ED0* pToggle1E8;                      // +0x1E8

    void Leave();
};

// Keeps a check box's state in a setting.
inline void Store_140CB2ED0(Setting_0000000140093760* pSetting, Toggle_140CB2ED0*& pToggle)
{
    sub_00000001407B3040(reinterpret_cast<Object_1407B3040*>(pSetting), pToggle->bOn);
}

// Remembers the panel's choices in the settings, closes it and tells its active children.
// 0x0000000140CB2ED0
void Panel_140CB2ED0::Leave()
{
    sub_00000001407B3040(reinterpret_cast<Object_1407B3040*>(sub_0000000140C2A580()), nDifficulty);
    if (pSlider1C0)
    {
        const int nValue = pSlider1C0->GetValue();
        Setting_0000000140093760* const pSetting = sub_0000000140C2A6A0();
        sub_00000001407B3040(reinterpret_cast<Object_1407B3040*>(pSetting), nValue);
    }
    if (pSlider1C8)
    {
        const int nValue = pSlider1C8->GetValue();
        Setting_0000000140093760* const pSetting = sub_0000000140C2A7D0();
        sub_00000001407B3040(reinterpret_cast<Object_1407B3040*>(pSetting), nValue);
    }
    if (pToggle1D0)
        Store_140CB2ED0(sub_0000000140C2A8F0(), pToggle1D0);
    if (pToggle1E0)
        Store_140CB2ED0(sub_0000000140C2AA10(), pToggle1E0);
    if (pToggle1D8)
        Store_140CB2ED0(sub_0000000140C2AB30(), pToggle1D8);
    Item_140CB4170* const pItem = sub_000000014047D030();
    if (pToggle1E8 && pItem && sub_0000000140B889E0(pItem->nType, nDifficulty, pItem->nLevel))
        Store_140CB2ED0(sub_0000000140C2AC50(), pToggle1E8);
    sub_00000001405FED20(reinterpret_cast<IObject_1405FED20*>(this));
    Widget_140CB2ED0** const pEnd = ppChildren + nChildren;
    for (Widget_140CB2ED0** it = ppChildren; it != pEnd; ++it)
    {
        if ((*it)->bActive)
            (*it)->Slot07();
    }
}
