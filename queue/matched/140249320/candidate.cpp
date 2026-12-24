#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_1401B7560
{
    char aData[0x2EC];
};

Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId);   // 0x0000000140067390

struct Node_140249320
{
    Record_1401B7560* pRecord;              // 0x00
    Node_140249320* pNext;                  // 0x08
    char unk0x10[0x3C];
    int nValue;                             // 0x44
};

struct List_140249320
{
    Node_140249320* pHead;                  // 0x00
    Node_140249320* pCurrent;               // 0x08
};

struct Unit_140249320
{
    char unk0x000[0x100];
    List_140249320* pList;                  // 0x100
    char unk0x108[0xB5];
    uint8_t nVersion;                       // 0x1BD
};

// Looks up the record for an id in the unit's data version, then makes the unit's list point at the first node that
// holds that record with the given value.
// 0x0000000140249320
void sub_0000000140249320(Unit_140249320* pUnit, int nId, int nValue)
{
    Record_1401B7560* pRecord = (Record_1401B7560*)((void*)sub_0000000140067390(pUnit ? pUnit->nVersion : 0, nId));
    D2_ASSERT(pRecord);
    D2_ASSERT(pUnit);
    List_140249320* pList = pUnit->pList;
    if (!pList)
        return;
    Node_140249320* pNode = pList->pHead;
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
