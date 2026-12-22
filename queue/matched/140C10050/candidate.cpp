struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 16-byte inline buffer; it owns its storage unless the capacity is negative.
struct String_14005CCC0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    ~String_14005CCC0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// Moves the strings in [pFirst, pLast) to pDest.
void sub_000000014005CFA0(String_14005CCC0* pFirst, String_14005CCC0* pLast, String_14005CCC0* pDest);   // 0x000000014005CFA0

struct Vector_140C10050
{
    String_14005CCC0* pData;                    // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the storage to hold at least nRequired elements (by half again at least).
// 0x0000000140C10050
void Vector_140C10050::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = (nCapacity >> 1) + nCapacity;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        String_14005CCC0* pNew = (String_14005CCC0*)pfnAlloc(pAllocator, nNew * sizeof(String_14005CCC0), 8);
        sub_000000014005CFA0(pData, pData + nSize, pNew);
        for (String_14005CCC0* pEnd = pData + nSize, *p = pData; p != pEnd; ++p)
            p->~String_14005CCC0();
        if (!bNotOwned)
        {
            String_14005CCC0* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
