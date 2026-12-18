// Env.cpp: whether the record 0x1402EF120 gives for the object has a nonzero value at +0x34 (the record asserted).
// Written from the disassembly.
#include "D2Assert.h"

struct sub_00000001402EF120_Record
{
    char _unk0x00[0x34];
    int n34;                                         // +0x34
};

sub_00000001402EF120_Record* sub_00000001402EF120(void* pObject);   // 0x00000001402EF120

// 0x0000000140351FD0
bool sub_0000000140351FD0(void* pObject)
{
    sub_00000001402EF120_Record* pRecord = sub_00000001402EF120(pObject);
#line 774 "D2Common\\src\\Environment\\Env.cpp"
    D2_ASSERT(pRecord);
    return pRecord->n34 != 0;
}
