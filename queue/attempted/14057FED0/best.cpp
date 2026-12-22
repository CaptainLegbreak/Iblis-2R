// iblis: std:c++17
// Appends a zero byte to the owner's byte vector (std::vector<char>::emplace_back with the engine allocator,
// reallocation inlined), runs 0x1405394F0 with the value, and returns the new byte.
#include <string.h>
typedef unsigned long long U64;
struct IAllocator_14053D7B0 { virtual void Slot0(); virtual void* Allocate(U64 nSize, U64 nAlign); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* p); };
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
[[noreturn]] void sub_00000001401B4B70();   // 0x00000001401B4B70
// iblis: differs its body only calls the [[noreturn]] _Xlength_error; declaring it noreturn keeps the original cold-path layout

struct Owner_14057FED0;
void sub_00000001405394F0(Owner_14057FED0* pOwner, int nValue);   // 0x00000001405394F0

struct Vector_14057FED0
{
    char* pFirst;       // 0x00
    char* pLast;        // 0x08
    char* pEnd;         // 0x10

    char& EmplaceBack();
};

struct Owner_14057FED0
{
    char pad00[0x38];
    Vector_14057FED0 tBytes;    // 0x38

    char* sub_000000014057FED0(int nValue);
};

inline char& Vector_14057FED0::EmplaceBack()
{
    char* pWhere = pLast;
    if (pWhere != pEnd)
    {
        *pWhere = 0;
        return *pLast++;
    }
    char*& rFirst = pFirst;
    char*& rLast = pLast;
    char*& rEnd = pEnd;
    const U64 nWhereOff = pWhere - rFirst;
    const U64 nOldSize = rLast - rFirst;
    const U64 nMax = 0xFFFFFFFF;
    if (nOldSize == nMax)
        sub_00000001401B4B70();
    const U64 nNewSize = nOldSize + 1;
    const U64 nOldCapacity = rEnd - rFirst;
    U64 nNewCapacity = nMax;
    if (nOldCapacity <= nMax - nOldCapacity / 2)
    {
        nNewCapacity = nOldCapacity + nOldCapacity / 2;
        if (nNewCapacity < nNewSize)
            nNewCapacity = nNewSize;
    }
    IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
    char* const pNew = (char*)pAllocator->Allocate(nNewCapacity, 1);
    char* const pConstructed = pNew + nWhereOff;
    *pConstructed = 0;
    if (pWhere == rLast)
    {
        memcpy(pNew, rFirst, rLast - rFirst);
    }
    else
    {
        memcpy(pNew, rFirst, pWhere - rFirst);
        memcpy(pConstructed + 1, pWhere, rLast - pWhere);
    }
    char* pOld = rFirst;
    if (pOld)
        sub_00000001406DC3E0()->Free(pOld);
    rFirst = pNew;
    rLast = pNew + nNewSize;
    rEnd = pNew + nNewCapacity;
    return *pConstructed;
}

// 0x000000014057FED0
char* Owner_14057FED0::sub_000000014057FED0(int nValue)
{
    tBytes.EmplaceBack();
    sub_00000001405394F0(this, nValue);
    return tBytes.pLast - 1;
}
