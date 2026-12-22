// iblis: std:c++17
#include <memory>
#include <utility>

extern const void* const g_0000000141658BC0;   // 0x0000000141658BC0
struct Array_14057EC00;
void sub_000000014057EC00(Array_14057EC00* pThis, Array_14057EC00* pOther);   // 0x000000014057EC00

struct Element_1405B7240
{
    char aData[0x10];
};
// An array with room for one element in place; the top bit of the capacity says it uses that room.
struct Array_14057EC00
{
    Element_1405B7240* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10
    char aStorage[0x10];                    // 0x18

    Array_14057EC00()
    {
        nCount = 0;
        pData = reinterpret_cast<Element_1405B7240*>(aStorage);
        nCapacity = 0x8000000000000001;
    }
};

struct Handle_1405BB4A0
{
    const void* nValue;                     // 0x00

    Handle_1405BB4A0(Handle_1405BB4A0&& tOther) : nValue(tOther.nValue) { tOther.nValue = g_0000000141658BC0; }
};

struct Record_1405BB4A0
{
    Handle_1405BB4A0 tHandle;               // 0x00
    Array_14057EC00 tEntries;               // 0x08

    Record_1405BB4A0(Record_1405BB4A0&& tOther) : tHandle(std::move(tOther.tHandle))
    {
        sub_000000014057EC00(&tEntries, &tOther.tEntries);
    }
};

// Moves the records of [pFirst, pLast) to raw storage at pDest and returns the end of the copy.
// 0x00000001405BB4A0
Record_1405BB4A0* sub_00000001405BB4A0(void* pUnused, Record_1405BB4A0* pFirst, Record_1405BB4A0* pLast, Record_1405BB4A0* pDest)
{
    return std::uninitialized_move(pFirst, pLast, pDest);
}
