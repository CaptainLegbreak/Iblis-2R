#include <memory>
#include <new>

struct Part_14051EDB0
{
    unsigned char aUnknown00[0x58];

    Part_14051EDB0(const Part_14051EDB0& tOther);   // 0x000000014051EDB0
};

struct OptionalBool_1405BB400
{
    bool bValue;    // 0x00
    bool bSet;      // 0x01

    OptionalBool_1405BB400(const OptionalBool_1405BB400& tOther) : bSet(tOther.bSet)
    {
        if (bSet)
            bValue = tOther.bValue;
    }
};

struct Record_1405BB400
{
    Part_14051EDB0 tFirst;          // 0x00
    Part_14051EDB0 tSecond;         // 0x58
    bool bB0;                       // 0xB0
    OptionalBool_1405BB400 tB1;     // 0xB1

    Record_1405BB400(const Record_1405BB400& tOther)
        : tFirst(tOther.tFirst), tSecond(tOther.tSecond), bB0(tOther.bB0), tB1(tOther.tB1) {}
    unsigned char aUnknownB3[5];
};

// Copy-constructs the records of a range in uninitialised storage.
// 0x00000001405BB400
Record_1405BB400* sub_00000001405BB400(void* pUnused, Record_1405BB400* pFirst, Record_1405BB400* pLast,
    Record_1405BB400* pOut)
{
    return std::uninitialized_copy(pFirst, pLast, pOut);
}
