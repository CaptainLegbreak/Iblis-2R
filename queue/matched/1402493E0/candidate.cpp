#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_1401B7560
{
    char aData[0x2EC];
};

Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId);   // 0x0000000140067390

struct Node_1402493E0
{
    Record_1401B7560* pRecord;              // 0x00
    Node_1402493E0* pNext;                  // 0x08
    char unk0x10[0x3C];
    int nValue;                             // 0x44
};

struct List_1402493E0
{
    Node_1402493E0* pHead;                  // 0x00
    char unk0x08[0x08];
    Node_1402493E0* pCurrent;               // 0x10
};

struct Unit_1402493E0
{
    char unk0x000[0x100];
    List_1402493E0* pList;                  // 0x100
    char unk0x108[0xB5];
    uint8_t nVersion;                       // 0x1BD
};

// Looks up the record for an id in the unit's data version, then makes the unit's list point at the first node that
// holds that record with the given value.
// 0x00000001402493E0
void sub_00000001402493E0(Unit_1402493E0* pUnit, int nId, int nValue)
{
    Record_1401B7560* pRecord = (Record_1401B7560*)((void*)sub_0000000140067390(pUnit ? pUnit->nVersion : 0, nId));
    D2_ASSERT(pRecord);
    D2_ASSERT(pUnit);
    List_1402493E0* pList = pUnit->pList;
    if (!pList)
        return;
    Node_1402493E0* pNode = pList->pHead;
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
