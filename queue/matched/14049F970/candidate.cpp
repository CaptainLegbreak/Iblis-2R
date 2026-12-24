#include "D2R/Allocator.h"

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140C4F430
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140C4F430
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140C4F430* pMessage);
};

struct Owner_1405FED20;
struct UI
{
    unsigned char reserved[0xD0];
    Owner_1405FED20* group;                            // +0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

inline void Send(Event_140C4F430* pMessage)
{
    auto pReceiver = reinterpret_cast<Manager_140C4F430*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
    if (pMessage->pData)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pMessage->pData);
}

struct Item_140CB4170
{
    char _unk0x000[0x122];
    unsigned short nType;                              // +0x122
    unsigned char nLevel;                              // +0x124
};
struct Setting_0000000140093760;
struct Object_1407B3040;
Item_140CB4170* sub_000000014047D030();   // 0x000000014047D030
// iblis: differs the function takes no argument; this caller leaves rcx alone
bool sub_0000000140B889E0(unsigned short nType, int nId, unsigned char nLevel);   // 0x0000000140B889E0
struct Handler_1406016E0;
struct Object_140C4D2B0;
struct Widget
{
    char _unk0x000[0x51];
    bool visible;                                      // +0x51
};
Widget* sub_00000001404922A0();   // 0x00000001404922A0
void sub_00000001406016E0(Handler_1406016E0* pThis, int nValue);   // 0x00000001406016E0
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
void sub_00000001405FECC0(Object_140C4D2B0* pObject);   // 0x00000001405FECC0
void sub_00000001407B3040(Object_1407B3040* pObject, int nInput);   // 0x00000001407B3040
Setting_0000000140093760* sub_0000000140C2A580();   // 0x0000000140C2A580
Setting_0000000140093760* sub_0000000140C2A6A0();   // 0x0000000140C2A6A0
Setting_0000000140093760* sub_0000000140C2A7D0();   // 0x0000000140C2A7D0
Setting_0000000140093760* sub_0000000140C2A8F0();   // 0x0000000140C2A8F0
Setting_0000000140093760* sub_0000000140C2AC50();   // 0x0000000140C2AC50

struct Widget_14049F970
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06();
    virtual void Slot07();                             // 0x38
    char _unk0x008[0x48];
    bool bActive;                                      // +0x50
};

struct OptionalInt_14049F970
{
    int nValue;                                        // +0x00
    bool bHasValue;                                    // +0x04
};

struct String_14049F970
{
    char* pData;                                       // +0x00
    unsigned long long nSize;                          // +0x08

    void Clear() { *pData = 0; nSize = 0; }
};

struct SpinBox_14049F710
{
    char _unk0x0000[0x12E4];
    OptionalInt_14049F970 tValue;                      // +0x12E4
};

struct CheckBox_14049F710
{
    char _unk0x000[0xA88];
    bool bChecked;                                     // +0xA88
};

struct Panel_14049F970
{
    char _unk0x000[0x58];
    Widget_14049F970** ppChildren;                     // +0x058
    unsigned long long nChildren;                      // +0x060
    char _unk0x068[0x2D0 - 0x68];
    OptionalInt_14049F970 tSelected;                   // +0x2D0
    char _unk0x2D8[0x358 - 0x2D8];
    bool bQuiet;                                       // +0x358
    char _unk0x359[0x38C - 0x359];
    int nDifficulty;                                   // +0x38C
    char _unk0x390[0x428 - 0x390];
    CheckBox_14049F710* pTerrorZones;                  // +0x428
    char _unk0x430[0x480 - 0x430];
    SpinBox_14049F710* pMaxPlayers;                    // +0x488
    SpinBox_14049F710* pMaxLevel;                      // +0x490
    CheckBox_14049F710* pLimitLevel;                   // +0x498
    char _unk0x4A0[0x08];
    String_14049F970 tSubPanel;                        // +0x4A8

    void Leave();
};

// Keeps a check box's state in a setting.
inline void Store_14049F970(Setting_0000000140093760* pSetting, CheckBox_14049F710*& pBox)
{
    sub_00000001407B3040(reinterpret_cast<Object_1407B3040*>(pSetting), pBox->bChecked);
}

inline void Store_14049F970(Setting_0000000140093760* pSetting, SpinBox_14049F710*& pBox)
{
    sub_00000001407B3040(reinterpret_cast<Object_1407B3040*>(pSetting), pBox->tValue.nValue);
}

// Closes the sub panel that is open, remembers the panel's choices in the settings and tells its active children.
// 0x000000014049F970
void Panel_14049F970::Leave()
{
    if (Widget* const pBlocker = sub_00000001404922A0())
        sub_00000001406016E0(reinterpret_cast<Handler_1406016E0*>(pBlocker), 1);
    UI* const pUI = g_0000000141E076A8;
    tSelected.bHasValue = false;
    if (pUI)
    {
        Widget* const pOpen = sub_0000000140620140(pUI, tSubPanel.pData);
        if (pOpen && pOpen->visible)
        {
            if (!bQuiet)
            {
                const auto nAction = HashName("ClosedPlaySubPanel");
                const auto nTarget = HashName("ConsoleLobby");
                Event_140C4F430 tEvent;
                tEvent.pData = nullptr;
                tEvent.bFlag = true;
                tEvent.nManager = nTarget;
                tEvent.nEvent = nAction;
                Send(&tEvent);
            }
            sub_00000001405FECC0(reinterpret_cast<Object_140C4D2B0*>(pOpen));
            tSubPanel.Clear();
        }
    }
    sub_00000001407B3040(reinterpret_cast<Object_1407B3040*>(sub_0000000140C2A580()), nDifficulty);
    if (pMaxPlayers && pMaxPlayers->tValue.bHasValue)
        Store_14049F970(sub_0000000140C2A6A0(), pMaxPlayers);
    if (pMaxLevel && pMaxLevel->tValue.bHasValue)
        Store_14049F970(sub_0000000140C2A7D0(), pMaxLevel);
    if (pLimitLevel)
        Store_14049F970(sub_0000000140C2A8F0(), pLimitLevel);
    Item_140CB4170* const pItem = sub_000000014047D030();
    if (pTerrorZones && pItem && sub_0000000140B889E0(pItem->nType, nDifficulty, pItem->nLevel))
        Store_14049F970(sub_0000000140C2AC50(), pTerrorZones);
    Widget_14049F970** const pEnd = ppChildren + nChildren;
    for (Widget_14049F970** it = ppChildren; it != pEnd; ++it)
    {
        if ((*it)->bActive)
            (*it)->Slot07();
    }
}
