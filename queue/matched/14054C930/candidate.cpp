#include <memory>
#include <new>

struct Part_1404B0A80
{
    unsigned char aUnknown00[0x58];

    Part_1404B0A80(const Part_1404B0A80& tOther);   // 0x00000001404B0A80
};

struct OptionalBool_14054C930
{
    bool bValue;    // 0x00
    bool bSet;      // 0x01

    OptionalBool_14054C930(const OptionalBool_14054C930& tOther) : bSet(tOther.bSet)
    {
        if (bSet)
            bValue = tOther.bValue;
    }
};

struct Record_14054C930
{
    Part_1404B0A80 tFirst;          // 0x00
    Part_1404B0A80 tSecond;         // 0x58
    bool bB0;                       // 0xB0
    OptionalBool_14054C930 tB1;     // 0xB1

    Record_14054C930(const Record_14054C930& tOther)
        : tFirst(tOther.tFirst), tSecond(tOther.tSecond), bB0(tOther.bB0), tB1(tOther.tB1) {}
    unsigned char aUnknownB3[5];
};

// Copy-constructs the records of a range in uninitialised storage.
// 0x000000014054C930
Record_14054C930* sub_000000014054C930(void* pUnused, Record_14054C930* pFirst, Record_14054C930* pLast,
    Record_14054C930* pOut)
{
    return std::uninitialized_copy(pFirst, pLast, pOut);
}
