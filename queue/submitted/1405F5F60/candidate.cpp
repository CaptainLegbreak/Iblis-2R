// iblis: std:c++17
// appends an element by moving it in; it may be one of the vector's own
#include <new>
struct IMemory_1405F5F60
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1405F5F60* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct String_1402A5050
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aText[0xA0];                       // 0x18

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
    __forceinline ~String_1402A5050()
    {
        if (!bBorrowed)
        {
            void* const pOld = pText;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Vector_1405F5F60
{
    String_1402A5050* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline String_1402A5050& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(String_1402A5050* p, String_1402A5050* pEnd, String_1402A5050* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) String_1402A5050(static_cast<String_1402A5050&&>(*p));
    }
    static __forceinline void DestroyRange(String_1402A5050* p, String_1402A5050* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~String_1402A5050();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            String_1402A5050* const pNew = static_cast<String_1402A5050*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(String_1402A5050), 16));
            MoveRange(pData, pData + nSize, pNew);
            DestroyRange(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(String_1402A5050&& tValue);
};

// 0x00000001405F5F60
void Vector_1405F5F60::PushBack(String_1402A5050&& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    String_1402A5050* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) String_1402A5050(static_cast<String_1402A5050&&>(pData[nIndex]));
    else
        new (pTo) String_1402A5050(static_cast<String_1402A5050&&>(tValue));
    ++nSize;
}
