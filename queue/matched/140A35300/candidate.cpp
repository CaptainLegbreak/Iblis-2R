// Flushes the pending link when there is one, then hands the target (slot 0x250) the two resolved addresses
// (each buffer's base plus its offset) and the flag.

struct D2Buffer140A35300Strc
{
    char pad0x00[0x10];
    unsigned long long nBase;           // 0x10
};

struct D2Target140A35300Strc;

struct D2TargetVtbl140A35300Strc
{
    void* pVirtuals[0x250 / 8];
    void (*pfn250)(D2Target140A35300Strc* pThis, unsigned long long nFirst, unsigned long long nSecond, int bFlag);   // 0x250
};

struct D2Target140A35300Strc
{
    D2TargetVtbl140A35300Strc* pVtbl;   // 0x00
};

struct D2Object140A35300Strc
{
    char pad0x00[0x40];
    void* pLink;                        // 0x40
    char pad0x48[0x38];
    D2Target140A35300Strc* pTarget;     // 0x80
};

struct D2Arg140A35300Strc
{
    D2Buffer140A35300Strc* pFirst;      // 0x00
    unsigned int nFirstOffset;          // 0x08
    char pad0x0C[4];
    D2Buffer140A35300Strc* pSecond;     // 0x10
    unsigned int nSecondOffset;         // 0x18
    unsigned char bFlag;                // 0x1C
};

void sub_0000000140A38BA0(void* pLink);   // 0x0000000140A38BA0
// iblis: differs called with the object itself in rcx

// 0x0000000140A35300
void sub_0000000140A35300(D2Object140A35300Strc* pObject, D2Arg140A35300Strc* pArg)
{
    D2Buffer140A35300Strc* pFirst = pArg->pFirst;
    D2Buffer140A35300Strc* pSecond = pArg->pSecond;
    if (pObject->pLink)
        sub_0000000140A38BA0(pObject);
    D2Target140A35300Strc* pTarget = pObject->pTarget;
    pTarget->pVtbl->pfn250(pTarget, pFirst->nBase + pArg->nFirstOffset, pSecond->nBase + pArg->nSecondOffset, pArg->bFlag);
}
