struct Name_0000000140C56B00
{
    void* aWords[5];
};

struct Callback_0000000140C56B00
{
    virtual void Slot0();
    virtual void Invoke(int* pStatus, Name_0000000140C56B00* pName);
};

struct CallbackSlot_0000000140C56B00
{
    unsigned long long nRaw;
    Callback_0000000140C56B00* Get()
    {
        if (*(unsigned char*)this & 1)
            return (Callback_0000000140C56B00*)(nRaw & ~1ull);
        return (Callback_0000000140C56B00*)this;
    }
};

struct Pending_0000000140C56B00
{
    Name_0000000140C56B00 name;            // 0x00
    CallbackSlot_0000000140C56B00 done;    // 0x28
};

struct Request_0000000140C56B00
{
    void* pUnknown;                        // 0x00
    Pending_0000000140C56B00 pending;      // 0x08
};

void sub_0000000140C81690(Request_0000000140C56B00* pRequest, const char* pFormat, int nStatus, Name_0000000140C56B00* pName);   // 0x0000000140C81690

// 0x0000000140C56B00
void sub_0000000140C56B00(Request_0000000140C56B00* pRequest, const int* pStatus)
{
    int nStatus = *pStatus;
    Pending_0000000140C56B00* pPending = &pRequest->pending;
    sub_0000000140C81690(pRequest, "Failed to revoke invite sent to %s", nStatus, &pPending->name);
    pPending->done.Get()->Invoke(&nStatus, &pPending->name);
}
