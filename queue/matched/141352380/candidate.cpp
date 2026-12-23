// Source by chat 2r-8hy5 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
struct Handle_14131F280
{
    unsigned long long* Restart();   // 0x000000014131F280
};

struct Channel_141352380
{
    virtual bool IsOpen();
    virtual void Slot1();
    virtual void Write(const void* pData, unsigned long long nSize);
};

struct Link_141352380
{
    char a00[0xB0];
    Channel_141352380* pChannel;            // 0xB0
    char aB8[0xD9 - 0xB8];
    bool bReady;                            // 0xD9
};

struct Session_141352380
{
    char a000[0x1E8];
    Link_141352380* pLink;                  // 0x1E8
    char a1F0[0x218 - 0x1F0];
    char tActivity[0x08];                   // 0x218
};

struct Writer_141352380
{
    void* pVtbl;                            // 0x00
    Session_141352380* pSession;            // 0x08

    int Write(const void* const* ppData, const unsigned long long* pnSize);
};

// Writes the bytes to the session's open channel and notes the activity; -1 when there is no open, ready channel.
// 0x0000000141352380
int Writer_141352380::Write(const void* const* ppData, const unsigned long long* pnSize)
{
    unsigned long long nSize = *pnSize;
    const void* pData = *ppData;
    Link_141352380* pLink = pSession->pLink;
    if (!pLink || !pLink->pChannel || !pLink->pChannel->IsOpen())
        return -1;
    int nWritten;
    pLink = pSession->pLink;
    if (pLink->bReady)
    {
        pLink->pChannel->Write(pData, nSize);
        nWritten = (int)nSize;
        if (nWritten > 0)
            ((Handle_14131F280*)(pSession->tActivity))->Restart();
    }
    else
    {
        nWritten = -1;
    }
    return nWritten;
}
