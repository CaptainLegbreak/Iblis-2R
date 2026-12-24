
#include <intrin.h>

struct Object_0000000140930360;
struct sub_0000000140919980Strc;
void sub_00000001407E4890(Object_0000000140930360* pObject);   // 0x00000001407E4890
void sub_0000000140919980(sub_0000000140919980Strc* p);   // 0x0000000140919980

struct RefCount_1407ED9A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Owner_1407ED9A0
{
    char unk0x00[0xA8];
    RefCount_1407ED9A0* pRep;              // 0xA8
    sub_0000000140919980Strc* pShared;     // 0xB0
    char unk0xB8[0x10];
    char aObjectC8[0xB0];                  // 0xC8
    char aObject178[0xB0];                 // 0x178
    char aObject228[0xB0];                 // 0x228
    char aObject2D8[0xB0];                 // 0x2D8
};

// Tears down the four members, releases the shared buffer, then drops the shared reference.
// 0x00000001407ED9A0
void sub_00000001407ED9A0(Owner_1407ED9A0* pThis)
{
    sub_00000001407E4890((Object_0000000140930360*)pThis->aObject2D8);
    sub_00000001407E4890((Object_0000000140930360*)pThis->aObject228);
    sub_00000001407E4890((Object_0000000140930360*)pThis->aObject178);
    sub_00000001407E4890((Object_0000000140930360*)pThis->aObjectC8);
    if (pThis->pShared)
        sub_0000000140919980(pThis->pShared);
    RefCount_1407ED9A0* pRep = pThis->pRep;
    if (pRep)
    {
        if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            pRep->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRep->DeleteThis();
        }
    }
}
