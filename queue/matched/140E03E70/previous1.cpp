extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Owner_140E03E70
{
    char unk0x00[0x18];
    int nCount;                     // 0x18
};

struct State_140E03E70
{
    void* aSlots[8];                // 0x00
    char unk0x40[0x28];
    void* pExtra;                   // 0x68
    char unk0x70[0x2D0];
    int nMode;                      // 0x340
    char unk0x344[0x204];
    void* pLast;                    // 0x548
};

struct Context_140E03E70
{
    Owner_140E03E70* pOwner;        // 0x00
    State_140E03E70* pState;        // 0x08
};

// Resets a context's state: clears its eight slots and extra pointer, zeroes the 0x200-byte block at +0x340 and sets
// its mode to 1, clears the last pointer, and zeroes the owner's count.
// 0x0000000140E03E70
void sub_0000000140E03E70(Context_140E03E70* pContext)
{
    pContext->pState->aSlots[0] = nullptr;
    pContext->pState->aSlots[1] = nullptr;
    pContext->pState->aSlots[2] = nullptr;
    pContext->pState->aSlots[3] = nullptr;
    pContext->pState->aSlots[4] = nullptr;
    pContext->pState->aSlots[5] = nullptr;
    pContext->pState->aSlots[6] = nullptr;
    pContext->pState->aSlots[7] = nullptr;
    pContext->pState->pExtra = nullptr;
    memset(&pContext->pState->nMode, 0, 0x200);
    pContext->pState->nMode = 1;
    pContext->pState->pLast = nullptr;
    pContext->pOwner->nCount = 0;
}
