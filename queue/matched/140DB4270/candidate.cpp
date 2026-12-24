struct Data_0000000140DB4270 { char pad0[0x479C]; int nValue; };
struct Entry_0000000140DB4270 { char pad0[0x18]; Data_0000000140DB4270** ppData; char pad20[0x10]; };
struct Object_0000000140DB4270
{
    char pad0[0x1C0];
    Entry_0000000140DB4270* pEntries;
    char pad1C8[0x1D4 - 0x1C8];
    int nIndex;
};

// 0x0000000140DB4270
int sub_0000000140DB4270(Object_0000000140DB4270* pObject, int** ppOut)
{
    int* pOut = *ppOut;
    if (pOut)
    {
        Entry_0000000140DB4270* pEntry = &pObject->pEntries[pObject->nIndex];
        if (pEntry)
        {
            *pOut = (*pEntry->ppData)->nValue;
            return 0;
        }
        return 1;
    }
    return 8;
}
