#include <memory>
#include <new>

struct String_14025D300
{
    char aData[0xB8];

    String_14025D300(String_14025D300&& tOther);   // 0x000000014025D300
};

struct Record_1407C8D80
{
    String_14025D300 tText;                 // 0x00
    int nB8;                                // 0xB8
    bool bBC;                               // 0xBC

    Record_1407C8D80(Record_1407C8D80& tOther)
        : tText(static_cast<String_14025D300&&>(tOther.tText)), nB8(tOther.nB8), bBC(tOther.bBC) {}
};

// Moves the records into uninitialised storage; returns the end.
// 0x00000001407C8D80
Record_1407C8D80* sub_00000001407C8D80(void* pUnused, Record_1407C8D80* pFirst, Record_1407C8D80* pLast, Record_1407C8D80* pOut)
{
    return std::uninitialized_copy(pFirst, pLast, pOut);
}
