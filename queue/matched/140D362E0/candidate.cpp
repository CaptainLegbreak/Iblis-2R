struct Item_140D37580
{
    char _unk0x000[0x122];
    unsigned short nType;                              // +0x122
    unsigned char nLevel;                              // +0x124
};
struct Setting_00000001400A4060;
struct Object_140824160;
struct Owner_14065D120;
struct IObject_14065D120;
struct UI
{
    unsigned char reserved[0xD0];
    Owner_14065D120* group;                            // +0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

Item_140D37580* sub_00000001404C9460();   // 0x00000001404C9460
// iblis: differs the function takes no argument; this caller leaves rcx alone
bool sub_0000000140C035C0(unsigned short nType, int nId, unsigned char nLevel);   // 0x0000000140C035C0
void sub_000000014065D120(Owner_14065D120* pThis, IObject_14065D120* pObject);   // 0x000000014065D120
void sub_0000000140824160(Object_140824160* pObject, int nInput);   // 0x0000000140824160
Setting_00000001400A4060* sub_0000000140CA6090();   // 0x0000000140CA6090
Setting_00000001400A4060* sub_0000000140CA61B0();   // 0x0000000140CA61B0
Setting_00000001400A4060* sub_0000000140CA62E0();   // 0x0000000140CA62E0
Setting_00000001400A4060* sub_0000000140CA6400();   // 0x0000000140CA6400
Setting_00000001400A4060* sub_0000000140CA6520();   // 0x0000000140CA6520
Setting_00000001400A4060* sub_0000000140CA6640();   // 0x0000000140CA6640
Setting_00000001400A4060* sub_0000000140CA6760();   // 0x0000000140CA6760

struct Widget_140D362E0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06();
    virtual void Slot07();                             // 0x38
    char _unk0x008[0x48];
    bool bActive;                                      // +0x50
};

struct Slider_140D362E0
{
    char _unk0x0000[0x12CC];
    int nValue;                                        // +0x12CC
    char _unk0x12D0[0x12E4 - 0x12D0];
    int nPending;                                      // +0x12E4
    bool bPending;                                     // +0x12E8

    int GetValue() const { return bPending ? nPending : nValue; }
};

struct Toggle_140D362E0
{
    char _unk0x000[0xA88];
    bool bOn;                                          // +0xA88
};

struct Panel_140D362E0
{
    char _unk0x000[0x58];
    Widget_140D362E0** ppChildren;                     // +0x058
    unsigned long long nChildren;                      // +0x060
    char _unk0x068[0x180 - 0x68];
    int nDifficulty;                                   // +0x180
    char _unk0x184[0x1C0 - 0x184];
    Slider_140D362E0* pSlider1C0;                      // +0x1C0
    Slider_140D362E0* pSlider1C8;                      // +0x1C8
    Toggle_140D362E0* pToggle1D0;                      // +0x1D0
    Toggle_140D362E0* pToggle1D8;                      // +0x1D8
    Toggle_140D362E0* pToggle1E0;                      // +0x1E0
    Toggle_140D362E0* pToggle1E8;                      // +0x1E8

    void Leave();
};

// Keeps a check box's state in a setting.
inline void Store_140D362E0(Setting_00000001400A4060* pSetting, Toggle_140D362E0*& pToggle)
{
    sub_0000000140824160(reinterpret_cast<Object_140824160*>(pSetting), pToggle->bOn);
}

// Remembers the panel's choices in the settings, closes it and tells its active children.
// 0x0000000140D362E0
void Panel_140D362E0::Leave()
{
    sub_0000000140824160(reinterpret_cast<Object_140824160*>(sub_0000000140CA6090()), nDifficulty);
    if (pSlider1C0)
    {
        const int nValue = pSlider1C0->GetValue();
        Setting_00000001400A4060* const pSetting = sub_0000000140CA61B0();
        sub_0000000140824160(reinterpret_cast<Object_140824160*>(pSetting), nValue);
    }
    if (pSlider1C8)
    {
        const int nValue = pSlider1C8->GetValue();
        Setting_00000001400A4060* const pSetting = sub_0000000140CA62E0();
        sub_0000000140824160(reinterpret_cast<Object_140824160*>(pSetting), nValue);
    }
    if (pToggle1D0)
        Store_140D362E0(sub_0000000140CA6400(), pToggle1D0);
    if (pToggle1E0)
        Store_140D362E0(sub_0000000140CA6520(), pToggle1E0);
    if (pToggle1D8)
        Store_140D362E0(sub_0000000140CA6640(), pToggle1D8);
    Item_140D37580* const pItem = sub_00000001404C9460();
    if (pToggle1E8 && pItem && sub_0000000140C035C0(pItem->nType, nDifficulty, pItem->nLevel))
        Store_140D362E0(sub_0000000140CA6760(), pToggle1E8);
    sub_000000014065D120(g_0000000141EF6910->group, reinterpret_cast<IObject_14065D120*>(this));
    Widget_140D362E0** const pEnd = ppChildren + nChildren;
    for (Widget_140D362E0** it = ppChildren; it != pEnd; ++it)
    {
        if ((*it)->bActive)
            (*it)->Slot07();
    }
}
