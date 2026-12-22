// iblis: std:c++17
// appends a copy of an element, which may be one of the vector's own
#include <new>
struct IMemory_1404DF2D0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1404DF2D0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct String_1404D4C60
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aText[0x3D];                       // 0x18

    String_1404D4C60(String_1404D4C60&& other);   // 0x00000001404D4C60
    __forceinline ~String_1404D4C60()
    {
        if (!bBorrowed)
        {
            void* const pOld = pText;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
void sub_00000001404D54C0(String_1404D4C60* pTo, const String_1404D4C60* pFrom);   // 0x00000001404D54C0
// iblis: differs the same function, seen through the types this unit names

struct Vector_1404DF2D0
{
    String_1404D4C60* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline String_1404D4C60& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void DestroyRange(String_1404D4C60* p, String_1404D4C60* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~String_1404D4C60();
    }
    static __forceinline void MoveRange(String_1404D4C60* p, String_1404D4C60* pEnd, String_1404D4C60* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) String_1404D4C60(static_cast<String_1404D4C60&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            String_1404D4C60* const pNew = static_cast<String_1404D4C60*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(String_1404D4C60), 16));
            String_1404D4C60* pTo = pNew;
            for (String_1404D4C60 *p = pData, *pEnd = pData + nSize; p != pEnd; ++pTo, ++p)
                new (pTo) String_1404D4C60(static_cast<String_1404D4C60&&>(*p));
            for (String_1404D4C60 *pEnd = pData + nSize, *p = pData; p != pEnd; ++p)
                p->~String_1404D4C60();
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const String_1404D4C60& tValue);
};

// 0x00000001404DF2D0
void Vector_1404DF2D0::PushBack(const String_1404D4C60& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    String_1404D4C60* const pTo = pData + nSize;
    if (nIndex < nSize)
        sub_00000001404D54C0(pTo, &pData[nIndex]);
    else
        sub_00000001404D54C0(pTo, &tValue);
    ++nSize;
}
