struct Dims_1410C1AD0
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

struct Storage_1410C1AD0
{
    char pad00[0x10];
    void* pData;                            // 0x10
};

struct Object_1410C1AD0
{
    Storage_1410C1AD0* pStorage;            // 0x00
};

void sub_00000001410C19A0(Object_1410C1AD0* pThis, void* pSource, Dims_1410C1AD0* pDims, void* pFormat, int nElementSize, void* pContext);   // 0x00000001410C19A0
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_00000001410DB7C0(void* pDest, void* pSource, int nSize);   // 0x00000001410DB7C0
// iblis: differs the storage here has 4-byte elements; the count is in bytes

// Builds the array through the base step, then runs its storage through 0x1410DB7C0 in place.
// 0x00000001410C1AD0
Object_1410C1AD0* sub_00000001410C1AD0(Object_1410C1AD0* pThis, void* pSource, Dims_1410C1AD0* pDims, void* pFormat, int nUnused, void* pContext)
{
    sub_00000001410C19A0(pThis, pSource, pDims, pFormat, 4, pContext);
    if (pThis->pStorage)
        sub_00000001410DB7C0(pThis->pStorage->pData, pThis->pStorage->pData, pDims->Count() * 4);
    return pThis;
}
