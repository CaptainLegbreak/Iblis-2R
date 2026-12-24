// Hands the target (slot 0x248) one region at the second buffer's address plus offset, together with the first
// buffer's address plus offset.

struct D2Buffer1409C2680Strc
{
    char pad0x00[0x10];
    unsigned long long nBase;           // 0x10
};

struct D2Region1409C2680Strc
{
    unsigned long long nAddress;        // 0x00
    int nFlags;                         // 0x08
};

struct D2Target1409C2680Strc;

struct D2TargetVtbl1409C2680Strc
{
    void* pVirtuals[0x248 / 8];
    void (*pfn248)(D2Target1409C2680Strc* pThis, D2Region1409C2680Strc* pRegions, int nRegions, unsigned long long* pAddress);   // 0x248
};

struct D2Target1409C2680Strc
{
    D2TargetVtbl1409C2680Strc* pVtbl;   // 0x00
};

struct D2Object1409C2680Strc
{
    char pad0x00[0x80];
    D2Target1409C2680Strc* pTarget;     // 0x80
};

// 0x00000001409C2680
void sub_00000001409C2680(D2Object1409C2680Strc* pObject, D2Buffer1409C2680Strc* pFirst, unsigned int nFirstOffset,
                          D2Buffer1409C2680Strc* pSecond, unsigned int nSecondOffset)
{
    D2Target1409C2680Strc* pTarget = pObject->pTarget;
    D2Region1409C2680Strc aRegions[1];
    aRegions[0].nAddress = pSecond->nBase + nSecondOffset;
    unsigned long long nAddress = pFirst->nBase + nFirstOffset;
    aRegions[0].nFlags = 0;
    pTarget->pVtbl->pfn248(pTarget, aRegions, 1, &nAddress);
}
