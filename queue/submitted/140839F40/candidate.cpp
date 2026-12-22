#include <memory>
#include <new>

struct String_1402A5050
{
    char aData[0xB8];

    String_1402A5050(String_1402A5050&& tOther);   // 0x00000001402A5050
};

struct Record_140839F40
{
    String_1402A5050 tText;                 // 0x00
    int nB8;                                // 0xB8
    bool bBC;                               // 0xBC

    Record_140839F40(Record_140839F40& tOther)
        : tText(static_cast<String_1402A5050&&>(tOther.tText)), nB8(tOther.nB8), bBC(tOther.bBC) {}
};

// Moves the records into uninitialised storage; returns the end.
// 0x0000000140839F40
Record_140839F40* sub_0000000140839F40(void* pUnused, Record_140839F40* pFirst, Record_140839F40* pLast, Record_140839F40* pOut)
{
    return std::uninitialized_copy(pFirst, pLast, pOut);
}
