// Starts a request through the owner's function table, or fails when the owner has no session.
struct Table_1409DB850
{
    void* pSlot0;
    int (*Start)(void* pContext, void* pCaller, int nId, void* pCallback, void* pUserData, void* pOwnerData);
};

struct Session_1409DB850
{
    char aUnk00[0x20];
    int nId;                                // 0x20
    char aUnk24[0x4D8 - 0x24];
    void* pHandle;                          // 0x4D8
    char aUnk4E0[0x10E0 - 0x4E0];
    Table_1409DB850* pTable;                // 0x10E0
};

struct Owner_1409DB850
{
    char aUnk00[0x98];
    void* pContext;                         // 0x98
    char aUnkA0[0x3A8 - 0xA0];
    Session_1409DB850* pSession;            // 0x3A8
};

struct Caller_1409DB850
{
    Owner_1409DB850* pOwner;
};

void sub_00000001409DB7F0(void* pArg);   // 0x00000001409DB7F0

// 0x00000001409DB850
int sub_00000001409DB850(Caller_1409DB850* pCaller)
{
    if (pCaller->pOwner->pSession->pHandle == nullptr)
    {
        return 0xA3;
    }
    return pCaller->pOwner->pSession->pTable->Start(pCaller->pOwner->pContext, pCaller, pCaller->pOwner->pSession->nId, sub_00000001409DB7F0, nullptr, pCaller->pOwner);
}
