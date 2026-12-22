struct Dims_1410C1790
{
    int aSize[3];                           // 0x00

    int Count() const
    {
        int n = aSize[0];
        for (int i = 1; i < 3; ++i)
            n *= aSize[i];
        return n;
    }
};

struct Storage_1410C1790
{
    char pad00[0x10];
    void* pData;                            // 0x10
};

struct Object_1410C1790
{
    Storage_1410C1790* pStorage;            // 0x00
};

void sub_00000001410C16C0(Object_1410C1790* pThis, void* pSource, Dims_1410C1790* pDims, void* pFormat);   // 0x00000001410C16C0
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_00000001410DB7C0(void* pDest, void* pSource, int nSize);   // 0x00000001410DB7C0
// iblis: differs the storage here has 4-byte elements; the count is in bytes

// Builds the array through the base step, then runs its storage through 0x1410DB7C0 in place.
// 0x00000001410C1790
Object_1410C1790* sub_00000001410C1790(Object_1410C1790* pThis, void* pSource, Dims_1410C1790* pDims, void* pFormat)
{
    sub_00000001410C16C0(pThis, pSource, pDims, pFormat);
    if (pThis->pStorage)
        sub_00000001410DB7C0(pThis->pStorage->pData, pThis->pStorage->pData, pDims->Count() * 4);
    return pThis;
}
