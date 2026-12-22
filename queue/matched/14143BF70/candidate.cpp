extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct Request_14143C820
{
    char* pIn;                      // 0x00
    unsigned long long nInSize;     // 0x08
    char* pOut;                     // 0x10
    unsigned long long nOutSize;    // 0x18
    unsigned long long nInUsed;     // 0x20
    unsigned long long nOutUsed;    // 0x28
};

struct Result_14143C820
{
    bool bDone;                     // 0x00
    int nCode;                      // 0x04

    Result_14143C820() : bDone(false), nCode(0) {}
};

struct Engine_14143C820
{
    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual bool Write(Request_14143C820* pRequest, const char* pData, unsigned long long* pSize);   // 0x20
    virtual int Step(Request_14143C820* pRequest);   // 0x28
    virtual void vf30(); virtual void vf38();
    virtual int GetState();                         // 0x40
    virtual void vf48(); virtual void vf50();
    virtual bool KeepsInput();                      // 0x58
};

struct Buffer_14143BF70
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    unsigned long long nUsed;       // 0x18
};

struct Stream_14143C820
{
    void* pVtbl;                    // 0x00
    Engine_14143C820* pEngine;      // 0x08
    char pad10[0x68 - 0x10];
    Buffer_14143BF70 tOut;          // 0x68
    char pad88[0x90 - 0x88];
    char* pInData;                  // 0x90
    char pad98[0xA8 - 0x98];
    unsigned long long nInSize;     // 0xA8
    unsigned long long nInUsed;     // 0xB0

    Result_14143C820 Handshake(Request_14143C820* pRequest);   // 0x000000014143C820
    bool Write(const char* pData, unsigned long long* pSize);
};

// 0x000000014143BF70
bool Stream_14143C820::Write(const char* pData, unsigned long long* pSize)
{
    unsigned long long nTotal = *pSize;
    *pSize = 0;
    if (pEngine->GetState() == 2)
        return false;
    if (pEngine->GetState() != 1)
    {
        Request_14143C820 tRequest;
        tRequest.pIn = pInData + nInUsed;
        tRequest.nInSize = nInSize - nInUsed;
        tRequest.pOut = tOut.pData + tOut.nUsed;
        tRequest.nOutSize = tOut.nSize - tOut.nUsed;
        tRequest.nInUsed = 0;
        tRequest.nOutUsed = 0;
        while (*pSize < nTotal)
        {
            unsigned long long nSize = nTotal - *pSize;
            bool bOk = pEngine->Write(&tRequest, pData + *pSize, &nSize);
            *pSize += nSize;
            if (!bOk)
            {
                if (pEngine->GetState() == 1)
                    Handshake(&tRequest);
                break;
            }
        }
        nInUsed += tRequest.nInUsed;
        tOut.nUsed += tRequest.nOutUsed;
        _ReadWriteBarrier();
        if (!pEngine->KeepsInput())
        {
            memcpy(pInData, pInData + nInUsed, nInSize - nInUsed);
            nInSize -= nInUsed;
            nInUsed = 0;
        }
    }
    return true;
}
