#include "D2R/Allocator.h"


static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

struct Event_140D2FC40
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140D2FC40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140D2FC40* pMessage);
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910



struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void SetActive(bool bActive);
    virtual void SetVisible(bool bVisible);
    char unk0x08[0x48];
    bool active;                                // 0x50
    bool visible;                               // 0x51
    char unk0x52[6];
    Widget** begin;                             // 0x58
    unsigned long long count;                   // 0x60
};
struct ListContent_140D2FC40
{
    char pad00[0x60];
    int nItems;                                 // 0x60
};
struct List_140D2FC40 : Widget
{
    char unk0x68[0xD8 - 0x68];
    ListContent_140D2FC40* pContent;            // 0xD8
    Event_140D2FC40 tAction;                    // 0xE0
};
struct Row_140D2FC40 : Widget
{
    char unk0x68[0x390 - 0x68];
    bool bLast;                                 // 0x390
};
// iblis: differs it adds a row to the list and returns it
Row_140D2FC40* sub_000000014067F9F0(List_140D2FC40* pList);   // 0x000000014067F9F0
// iblis: differs the same object, seen through the types this unit names

struct LadderInfo_140D2FC40
{
    char pad00[0x18];
    unsigned int nLadderId;                     // 0x18
};
struct GameState_140D2FC40;
extern void* default_instance_;   // 0x0000000141E0F938
struct GameState_140D2FC40
{
    char pad00[0x20];
    LadderInfo_140D2FC40* pLadder;              // 0x20

    const LadderInfo_140D2FC40& ladder() const
    {
        return pLadder != nullptr ? *pLadder : *static_cast<GameState_140D2FC40*>(default_instance_)->pLadder;
    }
};
struct Session_140D2FC40
{
    char pad000000[0x508040];
    GameState_140D2FC40 tState;                 // at the end of the padding
};
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
struct Game_140D2FC40
{
    char pad000000[0x50B4A8];
    Session_140D2FC40* pSession;                // 0x50B4A8
};

inline void SetData_140D2FC40(void** ppData, void* pData)
{
    void* pOld = *ppData;
            // non-original: a loop that vanishes; it only changes how the optimizer orders what is around it
            if (VanishingLoop(1)) *reinterpret_cast<volatile char*>(3) = 0;
    *ppData = pData;
    if (pOld)
        reinterpret_cast<IAllocator*>(g_0000000141A87F18)->Free(pOld);
}

struct ContextMenu_140D2FC40 : Widget
{
    char unk0x68[0x168 - 0x68];
    int nRows;                                  // 0x168
    char unk0x16C[4];
    List_140D2FC40* pRows;                      // 0x170
    List_140D2FC40* pActions;                   // 0x178
};

// Fills the context menu's two lists with hidden rows the first time, marks the last action row, then points the
// first action row at the current ladder.
// 0x0000000140D2FC40
void sub_0000000140D2FC40(ContextMenu_140D2FC40* pMenu)
{
    if (pMenu->pRows && pMenu->pRows->pContent->nItems == 0)
    {
        for (int i = 0; i < pMenu->nRows; ++i)
        {
            Row_140D2FC40* pRow = sub_000000014067F9F0(pMenu->pRows);
            if (pRow)
            {
                pRow->SetActive(false);
                pRow->SetVisible(false);
            }
        }
    }
    if (pMenu->pActions && pMenu->pActions->pContent->nItems == 0)
    {
        for (int i = 0; i < 3; ++i)
        {
            Row_140D2FC40* pRow = sub_000000014067F9F0(pMenu->pActions);
            if (pRow)
            {
                pRow->SetActive(false);
                pRow->SetVisible(false);
                if (i == 2)
                    pRow->bLast = true;
            }
        }
    }
    Game_140D2FC40* pGame = (Game_140D2FC40*)sub_0000000140C062C0();
    if (!pGame->pSession)
        return;
    unsigned long long nLadderId = pGame->pSession->tState.ladder().nLadderId;
    if (!nLadderId)
        return;
    auto nManager = sub_00000001400649B0("ontextMenuActions", 0xaf63fe4c86022652ull);
    auto nEvent = sub_00000001400649B0("howInLadder", 0xaf640e4c86024182ull);
    Event_140D2FC40 tEvent;
    tEvent.pData = nullptr;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    tEvent.bFlag = false;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), &nLadderId, sizeof(nLadderId));
    Event_140D2FC40& tAction = pMenu->pActions->tAction;
    tAction.nManager = tEvent.nManager;
    tAction.nEvent = tEvent.nEvent;
    SetData_140D2FC40(&tAction.pData, tEvent.pData);
    tAction.bFlag = tEvent.bFlag;
}
