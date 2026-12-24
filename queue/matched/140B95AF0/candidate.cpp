void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Message_00000001410FA070
{
    void MergeFrom(const Message_00000001410FA070& from);   // 0x00000001410FA070
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Reset();
};

struct Interface_140B95AF0
{
    void* pVtbl;
    char* pOwner;                   // 0x08
};

// Callback for the account-level session request: stores the session, or logs why it failed.
// 0x0000000140B95AF0
void sub_0000000140B95AF0(Interface_140B95AF0* pThis, const int* pResult, const Message_00000001410FA070* pSession)
{
    int nReason = *pResult;
    if (nReason == 0)
    {
        Message_00000001410FA070* pStored = (Message_00000001410FA070*)(pThis->pOwner + 0x28A8);
        if (pSession != pStored)
        {
            pStored->Reset();
            pStored->MergeFrom(*(const Message_00000001410FA070*)pSession);
        }
    }
    else
    {
        sub_0000000140B57020("BGSInterface", 4, "<>", 0, "Failed to retrieve account level session due to reason %d", nReason);
    }
}
