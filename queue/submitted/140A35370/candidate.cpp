// Hands the target (slot 0x248) one region at the second buffer's address plus offset, together with the first
// buffer's address plus offset.

struct D2Buffer140A35370Strc
{
    char pad0x00[0x10];
    unsigned long long nBase;           // 0x10
};

struct D2Region140A35370Strc
{
    unsigned long long nAddress;        // 0x00
    int nFlags;                         // 0x08
};

struct D2Target140A35370Strc;

struct D2TargetVtbl140A35370Strc
{
    void* pVirtuals[0x248 / 8];
    void (*pfn248)(D2Target140A35370Strc* pThis, D2Region140A35370Strc* pRegions, int nRegions, unsigned long long* pAddress);   // 0x248
};

struct D2Target140A35370Strc
{
    D2TargetVtbl140A35370Strc* pVtbl;   // 0x00
};

struct D2Object140A35370Strc
{
    char pad0x00[0x80];
    D2Target140A35370Strc* pTarget;     // 0x80
};

// 0x0000000140A35370
void sub_0000000140A35370(D2Object140A35370Strc* pObject, D2Buffer140A35370Strc* pFirst, unsigned int nFirstOffset,
                          D2Buffer140A35370Strc* pSecond, unsigned int nSecondOffset)
{
    D2Target140A35370Strc* pTarget = pObject->pTarget;
    D2Region140A35370Strc aRegions[1];
    aRegions[0].nAddress = pSecond->nBase + nSecondOffset;
    unsigned long long nAddress = pFirst->nBase + nFirstOffset;
    aRegions[0].nFlags = 0;
    pTarget->pVtbl->pfn248(pTarget, aRegions, 1, &nAddress);
}
