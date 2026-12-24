struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 16-byte inline buffer; it owns its storage unless the capacity is negative.
struct String_14005CCD0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    ~String_14005CCD0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// Moves the strings in [pFirst, pLast) to pDest.
void sub_000000014005CF80(String_14005CCD0* pFirst, String_14005CCD0* pLast, String_14005CCD0* pDest);   // 0x000000014005CF80

struct Vector_140B95390
{
    String_14005CCD0* pData;                    // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the storage to hold at least nRequired elements (by half again at least).
// 0x0000000140B95390
void Vector_140B95390::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = (nCapacity >> 1) + nCapacity;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        String_14005CCD0* pNew = (String_14005CCD0*)pfnAlloc(pAllocator, nNew * sizeof(String_14005CCD0), 8);
        sub_000000014005CF80(pData, pData + nSize, pNew);
        for (String_14005CCD0* pEnd = pData + nSize, *p = pData; p != pEnd; ++p)
            p->~String_14005CCD0();
        if (!bNotOwned)
        {
            String_14005CCD0* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
