struct Name_0000000140C569F0
{
    void* aWords[5];
};

struct Callback_0000000140C569F0
{
    virtual void Slot0();
    virtual void Invoke(int* pStatus, Name_0000000140C569F0* pName);
};

struct CallbackSlot_0000000140C569F0
{
    unsigned long long nRaw;
    Callback_0000000140C569F0* Get()
    {
        if (*(unsigned char*)this & 1)
            return (Callback_0000000140C569F0*)(nRaw & ~1ull);
        return (Callback_0000000140C569F0*)this;
    }
};

struct Pending_0000000140C569F0
{
    Name_0000000140C569F0 name;            // 0x00
    CallbackSlot_0000000140C569F0 done;    // 0x28
};

struct Request_0000000140C569F0
{
    void* pUnknown;                        // 0x00
    Pending_0000000140C569F0 pending;      // 0x08
};

void sub_0000000140C81690(Request_0000000140C569F0* pRequest, const char* pFormat, int nStatus, Name_0000000140C569F0* pName);   // 0x0000000140C81690

// 0x0000000140C569F0
void sub_0000000140C569F0(Request_0000000140C569F0* pRequest, const int* pStatus)
{
    int nStatus = *pStatus;
    Pending_0000000140C569F0* pPending = &pRequest->pending;
    sub_0000000140C81690(pRequest, "Failed to remove friend %s", nStatus, &pPending->name);
    pPending->done.Get()->Invoke(&nStatus, &pPending->name);
}
