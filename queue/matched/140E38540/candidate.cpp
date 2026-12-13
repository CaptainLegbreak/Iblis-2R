struct Data_0000000140E38540 { char pad0[0x479C]; int nValue; };
struct Entry_0000000140E38540 { char pad0[0x18]; Data_0000000140E38540** ppData; char pad20[0x10]; };
struct Object_0000000140E38540
{
    char pad0[0x1C0];
    Entry_0000000140E38540* pEntries;
    char pad1C8[0x1D4 - 0x1C8];
    int nIndex;
};

// 0x0000000140E38540
int sub_0000000140E38540(Object_0000000140E38540* pObject, int** ppOut)
{
    int* pOut = *ppOut;
    if (pOut)
    {
        Entry_0000000140E38540* pEntry = &pObject->pEntries[pObject->nIndex];
        if (pEntry)
        {
            *pOut = (*pEntry->ppData)->nValue;
            return 0;
        }
        return 1;
    }
    return 8;
}
