#include <new>

struct IAllocator_415AEB00;
struct IAllocatorVtbl_415AEB00
{
    void* pSlots[2];
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_415AEB00* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

extern void* g_00000001417CC910[];   // 0x00000001417CC910
extern void* g_00000001417D2E00[];   // 0x00000001417D2E00

// A protobuf message (vtable 0x1417CC910, 0x28 bytes).
struct Value_1410ED3D0
{
    void** pVtable;     // 0x00
    void* p08;          // 0x08
    void* p10;          // 0x10
    void* p18;          // 0x18
    void* p20;          // 0x20

    Value_1410ED3D0() : pVtable(g_00000001417CC910), p08(0), p10(0), p18(0), p20(0) {}
    Value_1410ED3D0(const Value_1410ED3D0& tFrom);
};
void sub_00000001411943E0(Value_1410ED3D0* pTo, const Value_1410ED3D0* pFrom);   // 0x00000001411943E0

inline Value_1410ED3D0::Value_1410ED3D0(const Value_1410ED3D0& tFrom)
    : pVtable(g_00000001417CC910), p08(0), p10(0), p18(0), p20(0)
{
    sub_00000001411943E0(this, &tFrom);
}

// Another protobuf message (vtable 0x1417D2E00, 0x28 bytes).
struct Message_1410EE890
{
    void** pVtable;     // 0x00
    void* p08;          // 0x08
    void* p10;          // 0x10
    void* p18;          // 0x18
    void* p20;          // 0x20

    Message_1410EE890(const Message_1410EE890& tFrom);
};
void sub_00000001411C5AE0(Message_1410EE890* pTo, const Message_1410EE890* pFrom);   // 0x00000001411C5AE0

inline Message_1410EE890::Message_1410EE890(const Message_1410EE890& tFrom)
    : pVtable(g_00000001417D2E00), p08(0), p10(0), p18(0), p20(0)
{
    sub_00000001411C5AE0(this, &tFrom);
}

// The callback slot of 0x141314010.
struct Slot_141314010
{
    unsigned long long nValue;
    int aStorage[8];

    Slot_141314010(Slot_141314010&& tOther) { nValue = 1; sub_000000014008F8C0(&nValue, &tOther.nValue); }
};

struct ValueVector_1410EE5F0
{
    Value_1410ED3D0* pData;                     // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nCount)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
        pData = (Value_1410ED3D0*)pfnAllocate(pAllocator, nCount * sizeof(Value_1410ED3D0), 16);
        nCapacity = nCount;
        bNotOwned = 0;
    }

    void Assign(const Value_1410ED3D0* pFirst, const Value_1410ED3D0* pLast)
    {
        unsigned long long nCount = pLast - pFirst;
        Reserve(nCount);
        for (unsigned long long i = 0; pFirst + i != pLast; ++i)
            new (&pData[i]) Value_1410ED3D0(pFirst[i]);
        nSize = nCount;
    }

    ValueVector_1410EE5F0(ValueVector_1410EE5F0&& tOther)
        : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0)
    {
        if (!tOther.bNotOwned)
        {
            pData = tOther.pData;
            nSize = tOther.nSize;
            nCapacity = tOther.nCapacity;
            tOther.nCapacity = 0;
            tOther.pData = nullptr;
            tOther.nSize = 0;
        }
        else
        {
            Assign(tOther.pData, tOther.pData + tOther.nSize);
        }
    }
};

struct Entry_1410EE890
{
    Slot_141314010 tCallback;           // 0x00
    ValueVector_1410EE5F0 tValues;      // 0x28
    Message_1410EE890 tMessage;         // 0x40

    Entry_1410EE890(Entry_1410EE890&& tOther);
};

// 0x00000001410EE890
Entry_1410EE890::Entry_1410EE890(Entry_1410EE890&& tOther)
    : tCallback(static_cast<Slot_141314010&&>(tOther.tCallback)),
      tValues(static_cast<ValueVector_1410EE5F0&&>(tOther.tValues)),
      tMessage(tOther.tMessage)
{
}
