// Flushes the pending link when there is one, then hands the target (slot 0x250) the two resolved addresses
// (each buffer's base plus its offset) and the flag.

struct D2Buffer1409C2610Strc
{
    char pad0x00[0x10];
    unsigned long long nBase;           // 0x10
};

struct D2Target1409C2610Strc;

struct D2TargetVtbl1409C2610Strc
{
    void* pVirtuals[0x250 / 8];
    void (*pfn250)(D2Target1409C2610Strc* pThis, unsigned long long nFirst, unsigned long long nSecond, int bFlag);   // 0x250
};

struct D2Target1409C2610Strc
{
    D2TargetVtbl1409C2610Strc* pVtbl;   // 0x00
};

struct D2Object1409C2610Strc
{
    char pad0x00[0x40];
    void* pLink;                        // 0x40
    char pad0x48[0x38];
    D2Target1409C2610Strc* pTarget;     // 0x80
};

struct D2Arg1409C2610Strc
{
    D2Buffer1409C2610Strc* pFirst;      // 0x00
    unsigned int nFirstOffset;          // 0x08
    char pad0x0C[4];
    D2Buffer1409C2610Strc* pSecond;     // 0x10
    unsigned int nSecondOffset;         // 0x18
    unsigned char bFlag;                // 0x1C
};

void sub_00000001409C5EB0(void* pLink);   // 0x00000001409C5EB0
// iblis: differs called with the object itself in rcx

// 0x00000001409C2610
void sub_00000001409C2610(D2Object1409C2610Strc* pObject, D2Arg1409C2610Strc* pArg)
{
    D2Buffer1409C2610Strc* pFirst = pArg->pFirst;
    D2Buffer1409C2610Strc* pSecond = pArg->pSecond;
    if (pObject->pLink)
        sub_00000001409C5EB0(pObject);
    D2Target1409C2610Strc* pTarget = pObject->pTarget;
    pTarget->pVtbl->pfn250(pTarget, pFirst->nBase + pArg->nFirstOffset, pSecond->nBase + pArg->nSecondOffset, pArg->bFlag);
}
