struct Owner_140B8F120;

struct Hooks_140B8F120
{
    int n00;                                                                        // 0x00
    int nFlags;                                                                     // 0x04
    char unk0x08[0x10 - 0x08];
    void (*pfnBefore)(Owner_140B8F120* pOwner, int nEvent, int nArg, void* pUser);  // 0x10
    void (*pfnAfter)(Owner_140B8F120* pOwner, int nEvent, void* pUser);             // 0x18
    void* pUser;                                                                    // 0x20
};

struct State_140B8F120
{
    char unk0x00[0x30];
    void* pValue;                                   // 0x30
};

struct Owner_140B8F120
{
    char unk0x000[0xE8];
    Hooks_140B8F120* pHooks;                        // 0xE8
    char unk0x0F0[0xCC0 - 0xF0];
    State_140B8F120* pState;                        // 0xCC0
};

// Reads the state's value, running the owner's event-5 hooks before and after when they are enabled.
// 0x0000000140B8F120
void* sub_0000000140B8F120(Owner_140B8F120* pOwner)
{
    Hooks_140B8F120* pBefore = pOwner->pHooks;
    if (pBefore && (pBefore->nFlags & 0x20) && pBefore->pfnBefore)
        pBefore->pfnBefore(pOwner, 5, 2, pBefore->pUser);
    void* pValue = pOwner->pState->pValue;
    Hooks_140B8F120* pAfter = pOwner->pHooks;
    if (pAfter && (pAfter->nFlags & 0x20) && pAfter->pfnAfter)
        pAfter->pfnAfter(pOwner, 5, pAfter->pUser);
    return pValue;
}
