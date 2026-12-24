// iblis: std:c++17
#include <atomic>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60


struct String_14130BD50;
String_14130BD50* sub_000000014005CDB0(String_14130BD50* pTo, const char* pData, unsigned long long nSize);   // 0x000000014005CDB0

struct String_14130BD50
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char szLocal[0x10];                     // 0x18

    String_14130BD50(String_14130BD50&& tOther);   // 0x000000014005D040
    __forceinline String_14130BD50(const String_14130BD50& tOther) { sub_000000014005CDB0(this, tOther.pData, tOther.nSize); }
};
struct Part58_1_14130BD50
{
    int n58;   // 0x00
    unsigned short n5C;   // 0x04

    __forceinline Part58_1_14130BD50(const Part58_1_14130BD50& o) : n58(o.n58), n5C(o.n5C) {}
    __forceinline Part58_1_14130BD50(Part58_1_14130BD50&& o) : n58(o.n58), n5C(o.n5C) {}
};
struct Part30_2_14130BD50
{
    String_14130BD50 t30;   // 0x00
    Part58_1_14130BD50 t58;   // 0x28

    __forceinline Part30_2_14130BD50(const Part30_2_14130BD50& o) : t30(o.t30), t58(o.t58) {}
    __forceinline Part30_2_14130BD50(Part30_2_14130BD50&& o) : t30(static_cast<String_14130BD50&&>(o.t30)), t58(static_cast<Part58_1_14130BD50&&>(o.t58)) {}
};
struct Entry_14130BD50
{
    String_14130BD50 t00;   // 0x00
    int n28;   // 0x28
    Part30_2_14130BD50 t30;   // 0x30
    String_14130BD50 t60;   // 0x60

    __forceinline Entry_14130BD50(const Entry_14130BD50& o) : t00(o.t00), n28(o.n28), t30(o.t30), t60(o.t60) {}
    __forceinline Entry_14130BD50(Entry_14130BD50&& o) : t00(static_cast<String_14130BD50&&>(o.t00)), n28(o.n28), t30(static_cast<Part30_2_14130BD50&&>(o.t30)), t60(static_cast<String_14130BD50&&>(o.t60)) {}
};
void sub_00000001412B9030(Entry_14130BD50* pFirst, Entry_14130BD50* pLast);   // 0x00000001412B9030

struct Vector_14130BD50
{
    Entry_14130BD50* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Entry_14130BD50* Move(Entry_14130BD50* pFirst, Entry_14130BD50* pLast, Entry_14130BD50* pTo)
    {
        for (; pFirst != pLast; ++pTo, ++pFirst)
            new (pTo) Entry_14130BD50(static_cast<Entry_14130BD50&&>(*pFirst));
        return pTo;
    }
    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Entry_14130BD50* pNew = (Entry_14130BD50*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_14130BD50), 0x10);
            Entry_14130BD50* pEnd = pData + nSize;
            Move(pData, pEnd, pNew);
            sub_00000001412B9030(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_14130BD50& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x000000014130BD50
void Vector_14130BD50::PushBack(const Entry_14130BD50& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_14130BD50* pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Entry_14130BD50(static_cast<const Entry_14130BD50&>(pData[nIndex]));
    else
        new (pTo) Entry_14130BD50(tValue);
    ++nSize;
}
