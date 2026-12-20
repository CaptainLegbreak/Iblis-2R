extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefObject_140B605D0
{
    virtual void Slot0();
    virtual void Destroy();
    volatile long nRefs;                    // 0x08
};

// An intrusive reference-counted pointer.
struct RefPtr_140B605D0
{
    RefObject_140B605D0* p;

    RefPtr_140B605D0(const RefPtr_140B605D0& tOther) : p(tOther.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
    ~RefPtr_140B605D0()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            p->Destroy();
    }
    RefPtr_140B605D0& operator=(const RefPtr_140B605D0& tOther)
    {
        if (p != tOther.p)
        {
            RefObject_140B605D0* pOld = p;
            p = tOther.p;
            if (p)
                _InterlockedExchangeAdd(&p->nRefs, 1);
            if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
                pOld->Destroy();
        }
        return *this;
    }
};

// One sector-aligned piece of a read.
struct Piece_140B605D0
{
    char* pBuffer;                          // +0x00
    unsigned long long nOffset;             // +0x08
    unsigned int nLength;                   // +0x10
    unsigned int nSkip;                     // +0x14 (head) / flag byte (body)
};

struct Request_140B605D0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    RefPtr_140B605D0 tFile;                 // 0x10
    void* pCallback;                        // 0x18
    void* pContext;                         // 0x20
    char* pHeadBuffer;                      // 0x28
    unsigned long long nHeadOffset;         // 0x30
    unsigned int nHeadLength;               // 0x38
    char pad3C[4];
    unsigned int nHeadSkip;                 // 0x40
    char pad44[0x50 - 0x44];
    unsigned long long nBodyOffset;         // 0x50
    unsigned int nBodyLength;               // 0x58
    bool bBodyDone;                         // 0x5C
    char pad5D[3];
    char* pBodyBuffer;                      // 0x60
    char* pTailBuffer;                      // 0x68
    unsigned long long nTailOffset;         // 0x70
    unsigned int nTailLength;               // 0x78
    char pad7C[4];
    unsigned int nTailSkip;                 // 0x80
};

struct Device_140B605D0
{
    char pad0[0xC];
    unsigned int nSectorSize;               // 0x0C
};

// Splits a read of nSize bytes at nOffset into an unaligned head, a whole-sector body and a tail, each aimed at
// its part of the caller's buffer, and records the file, callback and context on the request.
// 0x0000000140B605D0
void sub_0000000140B605D0(Device_140B605D0* pDevice, Request_140B605D0* pRequest, RefPtr_140B605D0 tFile, char* pBuffer,
                          unsigned long long nOffset, unsigned int nSize, void* pCallback, void* pContext)
{
    unsigned int nLeft = nSize;
    unsigned long long nAligned = nOffset & ~((unsigned long long)pDevice->nSectorSize - 1);
    pRequest->tFile = tFile;
    if (nOffset > nAligned)
    {
        unsigned int nSkip = (unsigned int)nOffset - (unsigned int)nAligned;
        pRequest->nHeadOffset = nAligned;
        unsigned int nRoom = pDevice->nSectorSize - nSkip;
        pRequest->pHeadBuffer = pBuffer;
        pRequest->nHeadSkip = nSkip;
        unsigned int nLength = nRoom < nLeft ? nRoom : nLeft;
        pRequest->nHeadLength = nLength;
        pBuffer += nLength;
        nAligned += pDevice->nSectorSize;
        nLeft -= nLength;
    }
    if (nLeft >= pDevice->nSectorSize)
    {
        pRequest->nBodyOffset = nAligned;
        unsigned int nLength = nLeft & (0 - pDevice->nSectorSize);
        pRequest->pBodyBuffer = pBuffer;
        pRequest->bBodyDone = false;
        pRequest->nBodyLength = nLength;
        pBuffer += nLength;
        nAligned += nLength;
        nLeft -= nLength;
    }
    if (nLeft)
    {
        pRequest->nTailOffset = nAligned;
        pRequest->nTailLength = nLeft;
        pRequest->pTailBuffer = pBuffer;
        pRequest->nTailSkip = 0;
    }
    pRequest->pCallback = pCallback;
    pRequest->pContext = pContext;
    pRequest->p00 = 0;
}
