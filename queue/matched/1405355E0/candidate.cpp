#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A 0xB8-byte element led by a string whose storage it owns unless the capacity is negative; 0x1402A5050 moves it.
struct String_1405355E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aRest[0xA0];

    String_1405355E0(String_1405355E0&& other);   // 0x00000001402A5050
    // iblis: differs its move constructor; verified as a function returning the element
    ~String_1405355E0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Vector_1405355E0
{
    String_1405355E0* pData;                    // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the storage to hold at least nRequired elements (by half again at least).
// 0x00000001405355E0
void Vector_1405355E0::Reserve(unsigned long long nRequired)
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
        String_1405355E0* pNew = (String_1405355E0*)pfnAlloc(pAllocator, nNew * sizeof(String_1405355E0), 0x10);
        String_1405355E0* pDest = pNew;
        for (String_1405355E0* p = pData, *pEnd = pData + nSize; p != pEnd; ++pDest, ++p)
            new (pDest) String_1405355E0(static_cast<String_1405355E0&&>(*p));
        for (String_1405355E0* pEnd = pData + nSize, *p = pData; p != pEnd; ++p)
            p->~String_1405355E0();
        if (!bNotOwned)
        {
            String_1405355E0* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
