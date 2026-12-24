struct Name_0000000140BDB5F0
{
    void* aWords[5];
};

struct Callback_0000000140BDB700
{
    virtual void Slot0();
    virtual void Invoke(int* pStatus, Name_0000000140BDB5F0* pName);
};

struct CallbackSlot_0000000140BDB700
{
    unsigned long long nRaw;
    Callback_0000000140BDB700* Get()
    {
        if (*(unsigned char*)this & 1)
            return (Callback_0000000140BDB700*)(nRaw & ~1ull);
        return (Callback_0000000140BDB700*)this;
    }
};

struct Pending_0000000140BDB700
{
    Name_0000000140BDB5F0 name;            // 0x00
    CallbackSlot_0000000140BDB700 done;    // 0x28
};

struct Request_0000000140BDB5F0
{
    void* pUnknown;                        // 0x00
    Pending_0000000140BDB700 pending;      // 0x08
};

void sub_0000000140C05D60(Request_0000000140BDB5F0* pRequest, const char* pFormat, int nStatus, Name_0000000140BDB5F0* pName);   // 0x0000000140C05D60

// 0x0000000140BDB700
void sub_0000000140BDB700(Request_0000000140BDB5F0* pRequest, const int* pStatus)
{
    int nStatus = *pStatus;
    Pending_0000000140BDB700* pPending = &pRequest->pending;
    sub_0000000140C05D60(pRequest, "Failed to revoke invite sent to %s", nStatus, &pPending->name);
    pPending->done.Get()->Invoke(&nStatus, &pPending->name);
}
