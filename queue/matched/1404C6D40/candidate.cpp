#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A 0xB8-byte element led by a string whose storage it owns unless the capacity is negative; 0x14025D300 moves it.
struct String_1404C6D40
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aRest[0xA0];

    String_1404C6D40(String_1404C6D40&& other);   // 0x000000014025D300
    // iblis: differs its move constructor; verified as a function returning the element
    ~String_1404C6D40()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Vector_1404C6D40
{
    String_1404C6D40* pData;                    // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the storage to hold at least nRequired elements (by half again at least).
// 0x00000001404C6D40
void Vector_1404C6D40::Reserve(unsigned long long nRequired)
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
        String_1404C6D40* pNew = (String_1404C6D40*)pfnAlloc(pAllocator, nNew * sizeof(String_1404C6D40), 0x10);
        String_1404C6D40* pDest = pNew;
        for (String_1404C6D40* p = pData, *pEnd = pData + nSize; p != pEnd; ++pDest, ++p)
            new (pDest) String_1404C6D40(static_cast<String_1404C6D40&&>(*p));
        for (String_1404C6D40* pEnd = pData + nSize, *p = pData; p != pEnd; ++p)
            p->~String_1404C6D40();
        if (!bNotOwned)
        {
            String_1404C6D40* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
