#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_1401B7560
{
    char aData[0x2EC];
};

Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90

struct Node_140290350
{
    Record_1401B7560* pRecord;              // 0x00
    Node_140290350* pNext;                  // 0x08
    char unk0x10[0x34];
    int nValue;                             // 0x44
};

struct List_140290350
{
    Node_140290350* pHead;                  // 0x00
    char unk0x08[0x08];
    Node_140290350* pCurrent;               // 0x10
};

struct Unit_140290350
{
    char unk0x000[0x100];
    List_140290350* pList;                  // 0x100
    char unk0x108[0xB5];
    uint8_t nVersion;                       // 0x1BD
};

// Looks up the record for an id in the unit's data version, then makes the unit's list point at the first node that
// holds that record with the given value.
// 0x0000000140290350
void sub_0000000140290350(Unit_140290350* pUnit, int nId, int nValue)
{
    Record_1401B7560* pRecord = (Record_1401B7560*)((void*)sub_000000014006CD90(pUnit ? pUnit->nVersion : 0, nId));
    D2_ASSERT(pRecord);
    D2_ASSERT(pUnit);
    List_140290350* pList = pUnit->pList;
    if (!pList)
        return;
    Node_140290350* pNode = pList->pHead;
    int bFound = 0;
    while (pNode && !bFound)
    {
        if (pNode->pRecord == pRecord && pNode->nValue == nValue)
            bFound = 1;
        else
            pNode = pNode->pNext;
    }
    if (bFound)
        pList->pCurrent = pNode;
}
