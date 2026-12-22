#include "D2Assert.h"

struct Handle_1400AF6A0
{
    int nId;    // 0x00
};

struct Entry_140087940
{
    unsigned char pad00[0x28];
    int nTarget;    // 0x28
};

void* sub_00000001400893F0(unsigned int nKey);   // 0x00000001400893F0
void sub_00000001400892B0(int nId);   // 0x00000001400892B0
int sub_00000001400AEC30();   // 0x00000001400AEC30

class Table_1400AF720;
void* sub_0000000140078940(Table_1400AF720* pThis);   // 0x0000000140078940
extern void* g_0000000141EDBBD0;   // 0x0000000141EDBBD0

class Table_1400AF720
{
public:
    Handle_1400AF6A0 sub_00000001400AF720(Handle_1400AF6A0* pHandle);
};

// Takes the handle's id, caches the table's current object, then returns the id its entry forwards to, releasing both.
// 0x00000001400AF720
Handle_1400AF6A0 Table_1400AF720::sub_00000001400AF720(Handle_1400AF6A0* pHandle)
{
    int nId = pHandle->nId;
    pHandle->nId = 0;
    void* pObject = sub_0000000140078940(this);
    D2_ASSERT(pObject);
    g_0000000141EDBBD0 = pObject;
    sub_00000001400AEC30();
    Handle_1400AF6A0 tResult;
    Entry_140087940* pEntry = ((Entry_140087940*)sub_00000001400893F0(nId));
    if (pEntry == nullptr)
    {
        tResult.nId = 0;
    }
    else
    {
        int nTarget = pEntry->nTarget;
        pEntry->nTarget = 0;
        tResult.nId = nTarget;
        sub_00000001400892B0(0);
    }
    sub_00000001400892B0(nId);
    return tResult;
}
