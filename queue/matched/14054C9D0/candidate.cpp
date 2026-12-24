// iblis: std:c++17
#include <memory>
#include <utility>

extern const void* const g_0000000141576E20;   // 0x0000000141576E20
struct Array_1405101F0;
void sub_00000001405101F0(Array_1405101F0* pThis, Array_1405101F0* pOther);   // 0x00000001405101F0

struct Element_140548770
{
    char aData[0x10];
};
// An array with room for one element in place; the top bit of the capacity says it uses that room.
struct Array_1405101F0
{
    Element_140548770* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10
    char aStorage[0x10];                    // 0x18

    Array_1405101F0()
    {
        nCount = 0;
        pData = reinterpret_cast<Element_140548770*>(aStorage);
        nCapacity = 0x8000000000000001;
    }
};

struct Handle_14054C9D0
{
    const void* nValue;                     // 0x00

    Handle_14054C9D0(Handle_14054C9D0&& tOther) : nValue(tOther.nValue) { tOther.nValue = g_0000000141576E20; }
};

struct Record_14054C9D0
{
    Handle_14054C9D0 tHandle;               // 0x00
    Array_1405101F0 tEntries;               // 0x08

    Record_14054C9D0(Record_14054C9D0&& tOther) : tHandle(std::move(tOther.tHandle))
    {
        sub_00000001405101F0(&tEntries, &tOther.tEntries);
    }
};

// Moves the records of [pFirst, pLast) to raw storage at pDest and returns the end of the copy.
// 0x000000014054C9D0
Record_14054C9D0* sub_000000014054C9D0(void* pUnused, Record_14054C9D0* pFirst, Record_14054C9D0* pLast, Record_14054C9D0* pDest)
{
    return std::uninitialized_move(pFirst, pLast, pDest);
}
