// iblis: std:c++17
// appends an element by moving it in; it may be one of the vector's own
#include <new>
struct IMemory_1405870C0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1405870C0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct String_14025D300
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aText[0xA0];                       // 0x18

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
    __forceinline ~String_14025D300()
    {
        if (!bBorrowed)
        {
            void* const pOld = pText;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Vector_1405870C0
{
    String_14025D300* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline String_14025D300& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(String_14025D300* p, String_14025D300* pEnd, String_14025D300* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) String_14025D300(static_cast<String_14025D300&&>(*p));
    }
    static __forceinline void DestroyRange(String_14025D300* p, String_14025D300* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~String_14025D300();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            String_14025D300* const pNew = static_cast<String_14025D300*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(String_14025D300), 16));
            MoveRange(pData, pData + nSize, pNew);
            DestroyRange(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(String_14025D300&& tValue);
};

// 0x00000001405870C0
void Vector_1405870C0::PushBack(String_14025D300&& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    String_14025D300* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) String_14025D300(static_cast<String_14025D300&&>(pData[nIndex]));
    else
        new (pTo) String_14025D300(static_cast<String_14025D300&&>(tValue));
    ++nSize;
}
