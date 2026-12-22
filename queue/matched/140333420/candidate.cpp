#include "D2Assert.h"

struct D2UnitStrc;

// Engine array view: pointer and count.
struct UnitArray_140333420
{
    D2UnitStrc** pData;                     // 0x00
    unsigned long long nCount;              // 0x08
    D2UnitStrc** begin() const { return pData; }
    D2UnitStrc** end() const { return pData + nCount; }
    unsigned long long size() const { return nCount; }
    D2UnitStrc* operator[](unsigned long long i) const { return pData[i]; }
};

struct D2ActiveRoomStrc
{
    char unk0x00[0x68];
    UnitArray_140333420 tUnits;             // 0x68
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit); // 0x14027EBF0

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_140333420(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// Returns 1 when pUnit is in the unit list of pOwner's room (after asserting that no entry is null).
// 0x0000000140333420
int sub_0000000140333420(D2UnitStrc* pOwner, D2UnitStrc* pUnit)
{
    DroppedBuffer_140333420(3);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pOwner);
    if (!pRoom)
        return 0;

    D2UnitStrc** ppEnd = pRoom->tUnits.end();
    for (D2UnitStrc** pp = pRoom->tUnits.begin(); pp != ppEnd; ++pp)
        D2_ASSERT(*pp);

    D2UnitStrc** ppUnits = pRoom->tUnits.pData;
    for (unsigned long long i = 0; i < pRoom->tUnits.nCount; ++i)
    {
        if (ppUnits[i] == pUnit)
            return 1;
    }
    return 0;
}
