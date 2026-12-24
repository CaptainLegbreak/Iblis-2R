// iblis: std:c++17
// appends a copy of an element, which may be one of the vector's own
#include <new>
struct IMemory_140492AF0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_140492AF0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct String_140488540
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aText[0x3D];                       // 0x18

    String_140488540(String_140488540&& other);   // 0x0000000140488540
    __forceinline ~String_140488540()
    {
        if (!bBorrowed)
        {
            void* const pOld = pText;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
void sub_0000000140488DA0(String_140488540* pTo, const String_140488540* pFrom);   // 0x0000000140488DA0
// iblis: differs the same function, seen through the types this unit names

struct Vector_140492AF0
{
    String_140488540* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline String_140488540& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void DestroyRange(String_140488540* p, String_140488540* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~String_140488540();
    }
    static __forceinline void MoveRange(String_140488540* p, String_140488540* pEnd, String_140488540* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) String_140488540(static_cast<String_140488540&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            String_140488540* const pNew = static_cast<String_140488540*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(String_140488540), 16));
            String_140488540* pTo = pNew;
            for (String_140488540 *p = pData, *pEnd = pData + nSize; p != pEnd; ++pTo, ++p)
                new (pTo) String_140488540(static_cast<String_140488540&&>(*p));
            for (String_140488540 *pEnd = pData + nSize, *p = pData; p != pEnd; ++p)
                p->~String_140488540();
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const String_140488540& tValue);
};

// 0x0000000140492AF0
void Vector_140492AF0::PushBack(const String_140488540& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    String_140488540* const pTo = pData + nSize;
    if (nIndex < nSize)
        sub_0000000140488DA0(pTo, &pData[nIndex]);
    else
        sub_0000000140488DA0(pTo, &tValue);
    ++nSize;
}
