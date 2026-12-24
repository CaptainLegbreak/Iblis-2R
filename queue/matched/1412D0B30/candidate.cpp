// Source by chat 2r-8hy5 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
struct Handle_141298CD0
{
    unsigned long long* Restart();   // 0x0000000141298CD0
};

struct Channel_1412D0B30
{
    virtual bool IsOpen();
    virtual void Slot1();
    virtual void Write(const void* pData, unsigned long long nSize);
};

struct Link_1412D0B30
{
    char a00[0xB0];
    Channel_1412D0B30* pChannel;            // 0xB0
    char aB8[0xD9 - 0xB8];
    bool bReady;                            // 0xD9
};

struct Session_1412D0B30
{
    char a000[0x1E8];
    Link_1412D0B30* pLink;                  // 0x1E8
    char a1F0[0x218 - 0x1F0];
    char tActivity[0x08];                   // 0x218
};

struct Writer_1412D0B30
{
    void* pVtbl;                            // 0x00
    Session_1412D0B30* pSession;            // 0x08

    int Write(const void* const* ppData, const unsigned long long* pnSize);
};

// Writes the bytes to the session's open channel and notes the activity; -1 when there is no open, ready channel.
// 0x00000001412D0B30
int Writer_1412D0B30::Write(const void* const* ppData, const unsigned long long* pnSize)
{
    unsigned long long nSize = *pnSize;
    const void* pData = *ppData;
    Link_1412D0B30* pLink = pSession->pLink;
    if (!pLink || !pLink->pChannel || !pLink->pChannel->IsOpen())
        return -1;
    int nWritten;
    pLink = pSession->pLink;
    if (pLink->bReady)
    {
        pLink->pChannel->Write(pData, nSize);
        nWritten = (int)nSize;
        if (nWritten > 0)
            ((Handle_141298CD0*)(pSession->tActivity))->Restart();
    }
    else
    {
        nWritten = -1;
    }
    return nWritten;
}
