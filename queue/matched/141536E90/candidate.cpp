struct Node_141536E90 { char aUnk00[0x28]; int nIndex; };
struct Iterator_141536E90 { Node_141536E90* pNode; };
void sub_00000001415378A0(Iterator_141536E90* pIterator);   // 0x00000001415378A0
struct Map_141536E90 { Node_141536E90* pHead; unsigned long long nSize; };
struct Array_141536E90 { void* pData; int nCount; };
struct Value_141536E90 { void* pData; signed char nType; };
// 0x0000000141536E90
int sub_0000000141536E90(Value_141536E90* pValue)
{
    switch (pValue->nType)
    {
    case 6:
    {
        Map_141536E90* pMap = (Map_141536E90*)pValue->pData;
        if (!pMap->nSize)
            return 0;
        Iterator_141536E90 tIt;
        tIt.pNode = pMap->pHead;
        sub_00000001415378A0(&tIt);
        return tIt.pNode->nIndex + 1;
    }
    case 7:
        return ((Array_141536E90*)pValue->pData)->nCount;
    case 0: case 1: case 2: case 3: case 4: case 5:
        return 0;
    }
    return 0;
}
