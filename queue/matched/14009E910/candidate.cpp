#include "D2Assert.h"

struct Handle_14009E890
{
    int nId;    // 0x00
};

struct Entry_140078AF0
{
    unsigned char pad00[0x28];
    int nTarget;    // 0x28
};

void* sub_000000014007A5A0(unsigned int nKey);   // 0x000000014007A5A0
void sub_000000014007A460(int nId);   // 0x000000014007A460
int sub_000000014009DE20();   // 0x000000014009DE20

class Table_14009E910;
void* sub_000000014006EA00(Table_14009E910* pThis);   // 0x000000014006EA00
extern void* g_0000000141DEC968;   // 0x0000000141DEC968

class Table_14009E910
{
public:
    Handle_14009E890 sub_000000014009E910(Handle_14009E890* pHandle);
};

// Takes the handle's id, caches the table's current object, then returns the id its entry forwards to, releasing both.
// 0x000000014009E910
Handle_14009E890 Table_14009E910::sub_000000014009E910(Handle_14009E890* pHandle)
{
    int nId = pHandle->nId;
    pHandle->nId = 0;
    void* pObject = sub_000000014006EA00(this);
    D2_ASSERT(pObject);
    g_0000000141DEC968 = pObject;
    sub_000000014009DE20();
    Handle_14009E890 tResult;
    Entry_140078AF0* pEntry = ((Entry_140078AF0*)sub_000000014007A5A0(nId));
    if (pEntry == nullptr)
    {
        tResult.nId = 0;
    }
    else
    {
        int nTarget = pEntry->nTarget;
        pEntry->nTarget = 0;
        tResult.nId = nTarget;
        sub_000000014007A460(0);
    }
    sub_000000014007A460(nId);
    return tResult;
}
