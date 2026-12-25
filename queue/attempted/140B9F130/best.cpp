#include <new>
#include <intrin.h>
int sub_00000001414B9D94();   // 0x00000001414B9D94
// iblis: differs it is __uncaught_exceptions, which returns the count that this unit compares

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    __forceinline String_1400357E0(const String_1400357E0& tOther) { sub_000000014005CDB0(this, tOther.pData, tOther.nSize); }
    static void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
};
template <class T> struct Optional_140B9F130
{
    alignas(T) char aValue[sizeof(T)];      // 0x00
    bool bHasValue;

    __forceinline Optional_140B9F130(const Optional_140B9F130& tOther)
    {
        bHasValue = tOther.bHasValue;
        if (bHasValue)
            new (aValue) T(*reinterpret_cast<const T*>(tOther.aValue));
    }
};
struct Key_140B9F130
{
    void* pValue;                           // 0x00
    bool bFlag;                             // 0x08

    __forceinline Key_140B9F130(const Key_140B9F130& tOther) : pValue(tOther.pValue), bFlag(tOther.bFlag) {}
};
struct Item_140BA01D0
{
    Key_140B9F130 tKey;                     // 0x00
    int nType;                              // 0x10
    String_1400357E0 tFirst;                // 0x18
    String_1400357E0 tSecond;               // 0x40
    Optional_140B9F130<long long> t68;      // 0x68
    Optional_140B9F130<String_1400357E0> t78;   // 0x78
    Optional_140B9F130<long long> tA8;      // 0xA8
    Optional_140B9F130<long long> tB8;      // 0xB8
    Optional_140B9F130<long long> tC8;      // 0xC8
    Optional_140B9F130<long long> tD8;      // 0xD8
};
struct Ring_140B9FDF0;
struct Iterator_140B9FDF0
{
    Ring_140B9FDF0* pRing;                  // 0x00
    unsigned long long nIndex;              // 0x08
};
// A ring of up to 100 items: it keeps one place more than it can hold, so that its two ends differ unless it is empty.
struct Ring_140B9FDF0
{
    unsigned long long nHead;               // 0x00
    unsigned long long nTail;               // 0x08
    Item_140BA01D0 aItems[101];             // 0x10

    __forceinline Item_140BA01D0* At(unsigned long long n) { return &aItems[n]; }
    __forceinline Iterator_140B9FDF0 Make(unsigned long long n) { return Iterator_140B9FDF0{this, n}; }

    Iterator_140B9FDF0 MakeRoom(Iterator_140B9FDF0 tFirst);   // 0x0000000140B9FDF0
    // iblis: differs the iterator goes by value: the caller makes a copy for it
    void CloseGapFromBack(Iterator_140B9FDF0 tFirst, Iterator_140B9FDF0 tLast);   // 0x0000000140BA01D0
    // iblis: differs the iterators go by value: the caller makes copies for them
    Item_140BA01D0* PushBack(const Item_140BA01D0& tItem);
};
__forceinline Iterator_140B9FDF0 Room(Ring_140B9FDF0* pRing, Iterator_140B9FDF0 tFirst) { return pRing->MakeRoom(tFirst); }
__forceinline Iterator_140B9FDF0 Room2(Ring_140B9FDF0* pRing, unsigned long long n) { alignas(16) Iterator_140B9FDF0 t = { pRing, n }; return pRing->MakeRoom(t); }
__forceinline Iterator_140B9FDF0 RoomC(Ring_140B9FDF0* pRing, const Iterator_140B9FDF0 tFirst) { alignas(16) const Iterator_140B9FDF0 t = tFirst; return pRing->MakeRoom(t); }
__forceinline void CloseGap(Ring_140B9FDF0* pRing, Iterator_140B9FDF0 tFirst, Iterator_140B9FDF0 tLast) { pRing->CloseGapFromBack(tFirst, tLast); }
__forceinline void CloseGap2(Ring_140B9FDF0* pRing, const Iterator_140B9FDF0& tFirst, const Iterator_140B9FDF0& tLast) { pRing->CloseGapFromBack(tFirst, tLast); }
// Room for new items at the back of a ring.
struct Room_140B9F130
{
    alignas(16) Iterator_140B9FDF0 tFirst;  // 0x00
    alignas(16) Iterator_140B9FDF0 tLast;   // 0x10
    __forceinline void Close(Ring_140B9FDF0* pRing) { pRing->CloseGapFromBack(tFirst, tLast); }
};
struct Room4_140B9F130
{
    Iterator_140B9FDF0 tFirst;              // 0x00
    Iterator_140B9FDF0 tLast;               // 0x10
    __forceinline void Close(Ring_140B9FDF0* pRing) { pRing->CloseGapFromBack(tFirst, tLast); }
};
struct Room5_140B9F130
{
    Iterator_140B9FDF0 tFirst;              // 0x00
    Iterator_140B9FDF0 tLast;               // 0x10
    __forceinline Room5_140B9F130(Ring_140B9FDF0* pRing, unsigned long long n, Iterator_140B9FDF0 tWhere) : tFirst(pRing->Make(n)), tLast(pRing->MakeRoom(tWhere)) {}
    __forceinline Room5_140B9F130(Ring_140B9FDF0* pRing, unsigned long long n) : Room5_140B9F130(pRing, n, pRing->Make(n)) {}
    __forceinline void Close(Ring_140B9FDF0* pRing) { pRing->CloseGapFromBack(tFirst, tLast); }
};
struct Room6_140B9F130
{
    Iterator_140B9FDF0 tFirst;              // 0x00
    Iterator_140B9FDF0 tLast;               // 0x10
    __forceinline Room6_140B9F130(Ring_140B9FDF0* pRing, unsigned long long n) : tFirst(pRing->Make(n)), tLast(Call(pRing, n)) {}
    __forceinline static Iterator_140B9FDF0 Call(Ring_140B9FDF0* pRing, unsigned long long n) { alignas(16) Iterator_140B9FDF0 tWhere = pRing->Make(n); for (int nOnce = 1; nOnce < 2; ++nOnce) {} return pRing->MakeRoom(tWhere); }
    __forceinline void Close(Ring_140B9FDF0* pRing) { pRing->CloseGapFromBack(tFirst, tLast); }
};
// Adds a copy of an item at the back and returns it.
// 0x0000000140B9F130
Item_140BA01D0* Ring_140B9FDF0::PushBack(const Item_140BA01D0& tItem)
{
    const unsigned long long nIndex = nTail;
    Room6_140B9F130 tRoom(this, nIndex);
    const int nExceptions = sub_00000001414B9D94();
    Item_140BA01D0* pItem = new (At(nIndex)) Item_140BA01D0(tItem);
    if (sub_00000001414B9D94() != nExceptions)
        CloseGapFromBack(tRoom.tFirst, tRoom.tLast);
    return pItem;
}
