#include "D2Assert.h"
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
struct D2UnitStrc_1401118C0
{
    int type;                               // 0x000
    int classId;                            // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    char pad010[0xE8 - 0x010];
    int nE8;                                // 0x0E8
    char pad0EC[0x128 - 0x0EC];
    unsigned int flagsEx;                   // 0x128
    char pad12C[0x1BD - 0x12C];
    unsigned char tableIndex;               // 0x1BD
};
struct Record_140214DE0
{
    char data[0x1C0];
};
Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140214DE0
struct Settings_1404D6780;
Settings_1404D6780* sub_00000001404D6780();   // 0x00000001404D6780
struct Unit_14057D9D0;
bool sub_000000014057D9D0(void* pUnused, Unit_14057D9D0* pUnit);   // 0x000000014057D9D0
struct Registry_1400BD800;
Registry_1400BD800* sub_00000001400BD800();   // 0x00000001400BD800
struct Entry_1400D4A90;
float sub_00000001400D4B00(void* pOwner, Entry_1400D4A90* pEntry, void* pTarget, int nId);   // 0x00000001400D4B00
struct Setting_0000000140093760;
Setting_0000000140093760* sub_00000001400998D0();   // 0x00000001400998D0
struct sub_00000001407B2D20_Pipe;
int sub_00000001407B2D20(sub_00000001407B2D20_Pipe* pPipe);   // 0x00000001407B2D20
// iblis: differs the parameters the caller really passes, and types of this unit
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
D2UnitStrc_1401118C0* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
struct Settings_077F30
{
    char pad00[0x08];
    int n08;                                // 0x08
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct AllocTable { void* aSlots[1]; void* (*allocate)(void*, unsigned long long, unsigned long long); };
inline void* Allocate(unsigned long long nSize, unsigned long long nAlign)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    auto pAllocate = (*(AllocTable**)pAllocator)->allocate;
    return pAllocate(pAllocator, nSize, nAlign);
}
struct Label_1401118C0
{
    int nItemId;                            // 0x00
    float fDistance;                        // 0x04
    int nTick;                              // 0x08
    bool bDropping;                         // 0x0C
    Label_1401118C0() : nItemId(0), fDistance(0.0f), nTick(0), bDropping(false) {}
};
struct LabelNode_1401118C0
{
    LabelNode_1401118C0* pPrev;             // 0x00
    LabelNode_1401118C0* pNext;             // 0x08
    Label_1401118C0 tLabel;                 // 0x10
};
struct LabelList_1401118C0
{
    LabelNode_1401118C0* pPrev;             // 0x00
    LabelNode_1401118C0* pNext;             // 0x08
    unsigned long long nCount;              // 0x10

    LabelNode_1401118C0* End() { return (LabelNode_1401118C0*)this; }
    void PushBack(const Label_1401118C0& tLabel)
    {
        LabelNode_1401118C0* pNode = (LabelNode_1401118C0*)Allocate(sizeof(LabelNode_1401118C0), 16);
        pNode->tLabel = tLabel;
        pNode->pPrev = pPrev;
        pNode->pNext = End();
        pPrev = pNode;
        pNode->pPrev->pNext = pNode;
        ++nCount;
    }
    void Erase(LabelNode_1401118C0* pNode)
    {
        pNode->pPrev->pNext = pNode->pNext;
        pNode->pNext->pPrev = pNode->pPrev;
        sub_0000000140B3AC60()->Free(pNode);
        --nCount;
    }
};

inline D2UnitStrc_1401118C0* FindUnit(int nId, int nType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nType], nId & 0x7F, nId, nType);
}
inline int ITEMS_GetItemType(D2UnitStrc_1401118C0* pItem)
{
    Record_140214DE0* pRecord = sub_0000000140214DE0(pItem->tableIndex, pItem->classId);
    D2_ASSERT(pRecord);
    return *(const short*)&pRecord->data[0x12E];
}
inline void UpdateLabel(LabelList_1401118C0* pList, D2UnitStrc_1401118C0* pItem, float fDistance)
{
    for (LabelNode_1401118C0* pNode = pList->pNext; pNode != pList->End(); pNode = pNode->pNext)
    {
        if (FindUnit(pNode->tLabel.nItemId, 4) == pItem)
        {
            if (fDistance == -1.0f)
                pList->Erase(pNode);
            else
                pNode->tLabel.fDistance = fDistance;
            return;
        }
    }
    if (fDistance != -1.0f)
    {
        int nId = pItem->id;
        Label_1401118C0 tLabel;
        tLabel.nItemId = nId;
        tLabel.fDistance = fDistance;
        tLabel.nTick = g_0000000141D22448->n08;
        if (pItem->mode == 5)
            tLabel.bDropping = true;
        pList->PushBack(tLabel);
    }
}

// Keeps the list of gold piles to pick up: enters the item with its distance, or takes it off when it is out of reach.
// 0x00000001401118C0
bool sub_00000001401118C0(LabelList_1401118C0* pList, D2UnitStrc_1401118C0* pPlayer, D2UnitStrc_1401118C0* pItem)
{
    if (!pItem || pItem->type != 4)
        return true;
    if (ITEMS_GetItemType(pItem) != 4)
        return true;
    if (!sub_000000014057D9D0(sub_00000001404D6780(), (Unit_14057D9D0*)pItem))
        return true;
    Registry_1400BD800* pRegistry = sub_00000001400BD800();
    const float fDistance = sub_00000001400D4B00(pRegistry, (Entry_1400D4A90*)pPlayer, pItem, 8);
    if (!sub_00000001407B2D20((sub_00000001407B2D20_Pipe*)sub_00000001400998D0()))
        return true;
    if (pItem->mode == 5 ? true : pItem->mode == 3)
        UpdateLabel(pList, pItem, fDistance);
    const bool bOwned = (pItem->flagsEx & 0x400) && pItem->nE8 == 0;
    return !g_0000000141DCF25F || bOwned;
}
