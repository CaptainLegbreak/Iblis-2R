// Flushes anything pending, then forwards a rectangle-like request to the target's slot 54, doubling the two sizes when the descriptor's flag is set.
struct Target_140A35960
{
    void** pVtbl;
};

typedef void (*Fn_140A35960)(Target_140A35960* pTarget, void* pData, int nFormat, unsigned int nWidth, unsigned int nHeight,
                             void* pExtra, unsigned long long nFlags);

struct Desc_140A35960
{
    char pad0[4];
    unsigned char bDouble;   // 0x04
    char pad5[3];
    int nFormat;             // 0x08
    char padC[4];
    void* pData;             // 0x10
};

struct Extra_140A35960
{
    char pad0[8];
    void* pValue;            // 0x08
};

struct Owner_140A35960
{
    char pad0[0x30];
    Target_140A35960* pTarget;   // 0x30
    char pad38[0x40 - 0x38];
    void* pPending;              // 0x40
};

void sub_0000000140A38BA0(void* pLink);   // 0x0000000140A38BA0

// 0x0000000140A35960
void sub_0000000140A35960(Owner_140A35960* pOwner, Desc_140A35960* pDesc, unsigned int nWidth, unsigned int nHeight,
                          Extra_140A35960* pExtra, unsigned int nFlags)
{
    if (pOwner->pPending)
        sub_0000000140A38BA0(pOwner);
    unsigned int nW = pDesc->bDouble ? nWidth * 2 : nWidth;
    unsigned int nH = pDesc->bDouble ? nHeight * 2 : nHeight;
    Target_140A35960* pTarget = pOwner->pTarget;
    ((Fn_140A35960)pTarget->pVtbl[0x1B0 / 8])(pTarget, pDesc->pData, pDesc->nFormat, nW, nH, pExtra->pValue, nFlags);
}
