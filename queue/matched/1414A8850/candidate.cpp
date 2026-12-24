struct Node_1414A8850 { char aUnk00[0x28]; int nIndex; };
struct Iterator_1414A8850 { Node_1414A8850* pNode; };
void sub_00000001414A9260(Iterator_1414A8850* pIterator);   // 0x00000001414A9260
struct Map_1414A8850 { Node_1414A8850* pHead; unsigned long long nSize; };
struct Array_1414A8850 { void* pData; int nCount; };
struct Value_1414A8850 { void* pData; signed char nType; };
// 0x00000001414A8850
int sub_00000001414A8850(Value_1414A8850* pValue)
{
    switch (pValue->nType)
    {
    case 6:
    {
        Map_1414A8850* pMap = (Map_1414A8850*)pValue->pData;
        if (!pMap->nSize)
            return 0;
        Iterator_1414A8850 tIt;
        tIt.pNode = pMap->pHead;
        sub_00000001414A9260(&tIt);
        return tIt.pNode->nIndex + 1;
    }
    case 7:
        return ((Array_1414A8850*)pValue->pData)->nCount;
    case 0: case 1: case 2: case 3: case 4: case 5:
        return 0;
    }
    return 0;
}
