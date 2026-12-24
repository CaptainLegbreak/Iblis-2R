#include "D2R/Allocator.h"


unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140CACDE0
{
    unsigned long long nManager;
    unsigned long long nEvent;
    void* pData;
    bool bFlag;
};

struct Manager_140CACDE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140CACDE0* pMessage);
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8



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
struct ListContent_140CACDE0
{
    char pad00[0x60];
    int nItems;                                 // 0x60
};
struct List_140CACDE0 : Widget
{
    char unk0x68[0xD8 - 0x68];
    ListContent_140CACDE0* pContent;            // 0xD8
    Event_140CACDE0 tAction;                    // 0xE0
};
struct Row_140CACDE0 : Widget
{
    char unk0x68[0x390 - 0x68];
    bool bLast;                                 // 0x390
};
// iblis: differs it adds a row to the list and returns it
Row_140CACDE0* sub_00000001406100A0(List_140CACDE0* pList);   // 0x00000001406100A0
// iblis: differs the same object, seen through the types this unit names

struct LadderInfo_140CACDE0
{
    char pad00[0x18];
    unsigned int nLadderId;                     // 0x18
};
struct GameState_140CACDE0;
extern void* Identity_default_instance_;   // 0x0000000141D20718
struct GameState_140CACDE0
{
    char pad00[0x20];
    LadderInfo_140CACDE0* pLadder;              // 0x20

    const LadderInfo_140CACDE0& ladder() const
    {
        return pLadder != nullptr ? *pLadder : *static_cast<GameState_140CACDE0*>(Identity_default_instance_)->pLadder;
    }
};
struct Session_140CACDE0
{
    char pad000000[0x508040];
    GameState_140CACDE0 tState;                 // at the end of the padding
};
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
struct Game_140CACDE0
{
    char pad000000[0x50B1F8];
    Session_140CACDE0* pSession;                // 0x50B4A8
};

inline void SetData_140CACDE0(void** ppData, void* pData)
{
    void* pOld = *ppData;
    // non-original, no code: an empty loop; that the function has one more loop changes how the optimizer goes round
    for (int nOnce = 1; nOnce; --nOnce) {}
    *ppData = pData;
    if (pOld)
        reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pOld);
}

struct ContextMenu_140CACDE0 : Widget
{
    char unk0x68[0x168 - 0x68];
    int nRows;                                  // 0x168
    char unk0x16C[4];
    List_140CACDE0* pRows;                      // 0x170
    List_140CACDE0* pActions;                   // 0x178
};

// Fills the context menu's two lists with hidden rows the first time, marks the last action row, then points the
// first action row at the current ladder.
// 0x0000000140CACDE0
void sub_0000000140CACDE0(ContextMenu_140CACDE0* pMenu)
{
    if (pMenu->pRows && pMenu->pRows->pContent->nItems == 0)
    {
        for (int i = 0; i < pMenu->nRows; ++i)
        {
            Row_140CACDE0* pRow = sub_00000001406100A0(pMenu->pRows);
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
            Row_140CACDE0* pRow = sub_00000001406100A0(pMenu->pActions);
            if (pRow)
            {
                pRow->SetActive(false);
                pRow->SetVisible(false);
                if (i == 2)
                    pRow->bLast = true;
            }
        }
    }
    Game_140CACDE0* pGame = (Game_140CACDE0*)sub_0000000140B8B7B0();
    if (!pGame->pSession)
        return;
    unsigned long long nLadderId = pGame->pSession->tState.ladder().nLadderId;
    if (!nLadderId)
        return;
    auto nManager = sub_000000014005FAB0("ontextMenuActions", 0xaf63fe4c86022652ull);
    auto nEvent = sub_000000014005FAB0("howInLadder", 0xaf640e4c86024182ull);
    Event_140CACDE0 tEvent;
    tEvent.pData = nullptr;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    tEvent.bFlag = false;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), &nLadderId, sizeof(nLadderId));
    Event_140CACDE0& tAction = pMenu->pActions->tAction;
    tAction.nManager = tEvent.nManager;
    tAction.nEvent = tEvent.nEvent;
    SetData_140CACDE0(&tAction.pData, tEvent.pData);
    tAction.bFlag = tEvent.bFlag;
}
