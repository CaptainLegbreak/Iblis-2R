// A getter: asserts the record and returns its 16-bit field at +0x02.
#include "D2Assert.h"

struct sub_000000014026CC00_Record
{
    unsigned short wUnk0x00;                // 0x00
    unsigned short wField;                  // 0x02
};

// 0x000000014026CC00
unsigned short sub_000000014026CC00(sub_000000014026CC00_Record* pRecord)
{
    D2_ASSERT(pRecord);
    return pRecord->wField;
}
