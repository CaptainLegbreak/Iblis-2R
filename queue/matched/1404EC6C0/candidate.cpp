#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_140CCA320
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140CCA320
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140CCA320* pMessage);
};

struct Owner_14065D120;
struct UI
{
    unsigned char reserved[0xD0];
    Owner_14065D120* group;                            // +0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140CCA320* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140CCA320*>(g_0000000141EF6910);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(pMessage->pData);
}

struct Item_140D37580
{
    char _unk0x000[0x122];
    unsigned short nType;                              // +0x122
    unsigned char nLevel;                              // +0x124
};
struct Setting_00000001400A4060;
struct Object_140824160;
Item_140D37580* sub_00000001404C9460();   // 0x00000001404C9460
// iblis: differs the function takes no argument; this caller leaves rcx alone
bool sub_0000000140C035C0(unsigned short nType, int nId, unsigned char nLevel);   // 0x0000000140C035C0
struct Handler_140670F90;
struct Object_140CC84C0;
struct Widget
{
    char _unk0x000[0x51];
    bool visible;                                      // +0x51
};
Widget* sub_00000001404DEA80();   // 0x00000001404DEA80
void sub_0000000140670F90(Handler_140670F90* pThis, int nValue);   // 0x0000000140670F90
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
void sub_000000014066E600(Object_140CC84C0* pObject);   // 0x000000014066E600
void sub_0000000140824160(Object_140824160* pObject, int nInput);   // 0x0000000140824160
Setting_00000001400A4060* sub_0000000140CA6090();   // 0x0000000140CA6090
Setting_00000001400A4060* sub_0000000140CA61B0();   // 0x0000000140CA61B0
Setting_00000001400A4060* sub_0000000140CA62E0();   // 0x0000000140CA62E0
Setting_00000001400A4060* sub_0000000140CA6400();   // 0x0000000140CA6400
Setting_00000001400A4060* sub_0000000140CA6760();   // 0x0000000140CA6760

struct Widget_1404EC6C0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06();
    virtual void Slot07();                             // 0x38
    char _unk0x008[0x48];
    bool bActive;                                      // +0x50
};

struct OptionalInt_1404EC6C0
{
    int nValue;                                        // +0x00
    bool bHasValue;                                    // +0x04
};

struct String_1404EC6C0
{
    char* pData;                                       // +0x00
    unsigned long long nSize;                          // +0x08

    void Clear() { *pData = 0; nSize = 0; }
};

struct SpinBox_1404EC460
{
    char _unk0x0000[0x12E4];
    OptionalInt_1404EC6C0 tValue;                      // +0x12E4
};

struct CheckBox_1404EC460
{
    char _unk0x000[0xA88];
    bool bChecked;                                     // +0xA88
};

struct Panel_1404EC6C0
{
    char _unk0x000[0x58];
    Widget_1404EC6C0** ppChildren;                     // +0x058
    unsigned long long nChildren;                      // +0x060
    char _unk0x068[0x2D0 - 0x68];
    OptionalInt_1404EC6C0 tSelected;                   // +0x2D0
    char _unk0x2D8[0x358 - 0x2D8];
    bool bQuiet;                                       // +0x358
    char _unk0x359[0x38C - 0x359];
    int nDifficulty;                                   // +0x38C
    char _unk0x390[0x428 - 0x390];
    CheckBox_1404EC460* pTerrorZones;                  // +0x428
    char _unk0x430[0x488 - 0x430];
    SpinBox_1404EC460* pMaxPlayers;                    // +0x488
    SpinBox_1404EC460* pMaxLevel;                      // +0x490
    CheckBox_1404EC460* pLimitLevel;                   // +0x498
    char _unk0x4A0[0x08];
    String_1404EC6C0 tSubPanel;                        // +0x4A8

    void Leave();
};

// Keeps a check box's state in a setting.
inline void Store_1404EC6C0(Setting_00000001400A4060* pSetting, CheckBox_1404EC460*& pBox)
{
    sub_0000000140824160(reinterpret_cast<Object_140824160*>(pSetting), pBox->bChecked);
}

inline void Store_1404EC6C0(Setting_00000001400A4060* pSetting, SpinBox_1404EC460*& pBox)
{
    sub_0000000140824160(reinterpret_cast<Object_140824160*>(pSetting), pBox->tValue.nValue);
}

// Closes the sub panel that is open, remembers the panel's choices in the settings and tells its active children.
// 0x00000001404EC6C0
void Panel_1404EC6C0::Leave()
{
    if (Widget* const pBlocker = sub_00000001404DEA80())
        sub_0000000140670F90(reinterpret_cast<Handler_140670F90*>(pBlocker), 1);
    UI* const pUI = g_0000000141EF6910;
    tSelected.bHasValue = false;
    if (pUI)
    {
        Widget* const pOpen = sub_000000014068FC60(pUI, tSubPanel.pData);
        if (pOpen && pOpen->visible)
        {
            if (!bQuiet)
            {
                const auto nAction = HashName("ClosedPlaySubPanel");
                const auto nTarget = HashName("ConsoleLobby");
                Event_140CCA320 tEvent;
                tEvent.pData = nullptr;
                tEvent.bFlag = true;
                tEvent.nManager = nTarget;
                tEvent.nEvent = nAction;
                Send(&tEvent);
            }
            sub_000000014066E600(reinterpret_cast<Object_140CC84C0*>(pOpen));
            tSubPanel.Clear();
        }
    }
    sub_0000000140824160(reinterpret_cast<Object_140824160*>(sub_0000000140CA6090()), nDifficulty);
    if (pMaxPlayers && pMaxPlayers->tValue.bHasValue)
        Store_1404EC6C0(sub_0000000140CA61B0(), pMaxPlayers);
    if (pMaxLevel && pMaxLevel->tValue.bHasValue)
        Store_1404EC6C0(sub_0000000140CA62E0(), pMaxLevel);
    if (pLimitLevel)
        Store_1404EC6C0(sub_0000000140CA6400(), pLimitLevel);
    Item_140D37580* const pItem = sub_00000001404C9460();
    if (pTerrorZones && pItem && sub_0000000140C035C0(pItem->nType, nDifficulty, pItem->nLevel))
        Store_1404EC6C0(sub_0000000140CA6760(), pTerrorZones);
    Widget_1404EC6C0** const pEnd = ppChildren + nChildren;
    for (Widget_1404EC6C0** it = ppChildren; it != pEnd; ++it)
    {
        if ((*it)->bActive)
            (*it)->Slot07();
    }
}
