void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct Message_000000014117E590
{
    void MergeFrom(const Message_000000014117E590& from);   // 0x000000014117E590
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Reset();
};

struct Interface_140C107B0
{
    void* pVtbl;
    char* pOwner;                   // 0x08
};

// Callback for the account-level session request: stores the session, or logs why it failed.
// 0x0000000140C107B0
void sub_0000000140C107B0(Interface_140C107B0* pThis, const int* pResult, const Message_000000014117E590* pSession)
{
    int nReason = *pResult;
    if (nReason == 0)
    {
        Message_000000014117E590* pStored = (Message_000000014117E590*)(pThis->pOwner + 0x2B28);
        if (pSession != pStored)
        {
            pStored->Reset();
            pStored->MergeFrom(*(const Message_000000014117E590*)pSession);
        }
    }
    else
    {
        sub_0000000140BD1C10("BGSInterface", 4, "<>", 0, "Failed to retrieve account level session due to reason %d", nReason);
    }
}
