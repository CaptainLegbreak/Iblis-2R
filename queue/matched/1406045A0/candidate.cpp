struct Array_1405A2CE0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[0x180];                    // 0x18
    void* p198;                             // 0x198
};
void sub_00000001405A2CE0(Array_1405A2CE0* pThis, Array_1405A2CE0* pFrom);   // 0x00000001405A2CE0

inline void ConstructElement(Array_1405A2CE0* pDest, Array_1405A2CE0* pSource)
{
    pDest->pData = pDest->aInline;
    pDest->nSize = 0;
    pDest->nCapacity = 0x8000000000000008;
    sub_00000001405A2CE0(pDest, pSource);
    pDest->p198 = pSource->p198;
}

// Moves the elements of [pFirst, pLast) into uninitialised storage at pDest and returns the end of the copies.
// 0x00000001406045A0
Array_1405A2CE0* sub_00000001406045A0(void* pAllocator, Array_1405A2CE0* pFirst, Array_1405A2CE0* pLast,
                                         Array_1405A2CE0* pDest)
{
    if (pFirst != pLast)
    {
        // non-original: the source walks the source range through its byte distance from the destination. The
        // original was probably a plain two-pointer loop (std::_Uninitialized_move); written that way MSVC keeps two
        // induction variables, where the image has one (dest) and reads the source as dest + delta.
        long long nDelta = (char*)pFirst - (char*)pDest;
        do
        {
            ConstructElement(pDest, (Array_1405A2CE0*)((char*)pDest + nDelta));
            ++pDest;
        } while ((Array_1405A2CE0*)((char*)pDest + nDelta) != pLast);
    }
    return pDest;
}
