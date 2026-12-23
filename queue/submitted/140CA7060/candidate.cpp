// The empty loops in this unit are not original: they leave no code and only settle the order of instructions.
#include <intrin.h>

struct Frame_140D16450
{
    int nFormat;                            // 0x00
    char unk04[0x14];                       // 0x04
    unsigned int nWidth;                    // 0x18
    unsigned int nHeight;                   // 0x1C
};
struct Pixels_140D16450
{
    char unk00[0x24];                       // 0x00
    unsigned int nWidth;                    // 0x24
    unsigned int nHeight;                   // 0x28
};
struct Context_140D166C0
{
    char aData[0x38];
};
Frame_140D16450* sub_0000000140D166C0(const void* pData, unsigned long long nSize, Context_140D166C0* pContext);   // 0x0000000140D166C0
// iblis: differs the same object under the type this unit uses

struct Texture_140D16450
{
    char unk00[8];                          // 0x00
    Context_140D166C0 tColor;               // 0x08
    Context_140D166C0 tAlpha;               // 0x40
    bool bAlpha;                            // 0x78
    Pixels_140D16450* pPixels;              // 0x80

    void Upload(const Frame_140D16450* pFrame);   // 0x0000000140D16450
    bool Decode(const void* pColor, unsigned long long nColorSize, const void* pAlpha, unsigned long long nAlphaSize);   // 0x0000000140D16860
};
void sub_0000000140D158C0(Texture_140D16450* pTexture, const Frame_140D16450* pFrame);   // 0x0000000140D158C0

struct RefCount_140CA7FF0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Destroy();                 // 0x10
    virtual void DeleteThis();              // 0x18
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

// A decoded packet: the color data, the alpha data when the movie has any, and its time.
struct Packet_140CA7060
{
    const void* pColor;                     // 0x00
    unsigned long long nColorSize;          // 0x08
    char unk0x10[8];                        // 0x10
    const void* pAlpha;                     // 0x18
    unsigned long long nAlphaSize;          // 0x20
    char unk0x28[8];                        // 0x28
    unsigned long long nTime;               // 0x30
};

inline void SwapCount(RefCount_140CA7FF0*& pFirst, RefCount_140CA7FF0*& pSecond)
{
    for (int nOnce = 1; nOnce; --nOnce) {}
    RefCount_140CA7FF0* pOld = pFirst;
    pFirst = pSecond;
    pSecond = pOld;
}

struct SharedPacket_140CA7060
{
    Packet_140CA7060* pObject;              // 0x00
    RefCount_140CA7FF0* pCount;             // 0x08

    SharedPacket_140CA7060(const SharedPacket_140CA7060& tOther)
    {
        RefCount_140CA7FF0* pRep = tOther.pCount;
        Packet_140CA7060* pNew = tOther.pObject;
        if (pRep)
        {
            long nUses = pRep->nUses;
            for (;;)
            {
                if (nUses == 0)
                {
                    pNew = nullptr;
                    break;
                }
                const long nSeen = _InterlockedCompareExchange(&pRep->nUses, nUses + 1, nUses);
                if (nSeen == nUses)
                    break;
                nUses = nSeen;
            }
        }
        pObject = pNew;
        pCount = pRep;
    }
    ~SharedPacket_140CA7060()
    {
        RefCount_140CA7FF0* pRep = pCount;
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            pRep->Destroy();
            if (_InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
                pRep->DeleteThis();
        }
    }
    SharedPacket_140CA7060& operator=(SharedPacket_140CA7060&& tOther)
    {
        pObject = tOther.pObject;
        SwapCount(pCount, tOther.pCount);
        return *this;
    }
};

struct Entry_140CA7FF0;
struct Queue_140CA7FF0
{
    Entry_140CA7FF0** ppMap;                // 0x00
    unsigned long long nMapSize;            // 0x08
    unsigned long long nOffset;             // 0x10
    unsigned long long nSize;               // 0x18

    const SharedPacket_140CA7060& front() const
    {
        return reinterpret_cast<SharedPacket_140CA7060**>(ppMap)[(nOffset >> 3) & (nMapSize - 1)][nOffset & 7];
    }
};
void sub_0000000140CA7FF0(Queue_140CA7FF0* pThis);   // 0x0000000140CA7FF0

struct Player_140CA7060
{
    char unk0x00[0x10];
    unsigned long long nTime;               // 0x10
    Queue_140CA7FF0 tQueue;                 // 0x18
    SharedPacket_140CA7060 tCurrent;        // 0x38
    char unk0x48[8];
    Texture_140D16450 tTexture;             // 0x50
    unsigned long long nDecoded;            // 0xD8
    char unk0xE0[8];
    bool bAlpha;                            // 0xE8

    bool DecodeCurrent();
};

extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(unsigned long long* pCount);
typedef unsigned long long (*GetFrequency_140CA7060)();
extern GetFrequency_140CA7060 g_0000000141D1CA38;   // 0x0000000141D1CA38
// iblis: differs the same object under the type this unit uses

inline unsigned long long ToNanoseconds(unsigned long long nCounter)
{
    const unsigned long long nFrequency = g_0000000141D1CA38();
    return nCounter / nFrequency * 1000000000ull + nCounter % nFrequency * 1000000000ull / nFrequency;
}

inline bool DecodeColor(Texture_140D16450* const& pTexture, const void* const& pData, const unsigned long long& nSize)
{
    if (!pTexture->pPixels)
        return false;
    const Frame_140D16450* pFrame = sub_0000000140D166C0(pData, nSize, &pTexture->tColor);
    const int bFailed = !pFrame;
    if (bFailed)
        return false;
    pTexture->pPixels->nWidth = pFrame->nWidth;
    pTexture->pPixels->nHeight = pFrame->nHeight;
    if (pFrame->nFormat == 0x102)
        sub_0000000140D158C0(pTexture, pFrame);
    else if (pFrame->nFormat == 0x106)
        pTexture->Upload(pFrame);
    return true;
}

inline bool TakePacket(Player_140CA7060* pThis)
{
    if (!pThis->tQueue.nSize)
        return false;
    pThis->tCurrent = SharedPacket_140CA7060(pThis->tQueue.front());
    pThis->nTime = pThis->tCurrent.pObject->nTime;
    sub_0000000140CA7FF0(&pThis->tQueue);
    return true;
}

// The caller's second argument is not read; its slot takes the clock.
// Decodes every packet that waits: returns 0 when all went well, 2 when one could not be decoded.
// 0x0000000140CA7060
int sub_0000000140CA7060(Player_140CA7060* pThis, unsigned long long nCounter)
{
    bool bGood = true;
    while (TakePacket(pThis) && bGood)
    {
        struct { const Packet_140CA7060* p; } tPacket;   // non-original: a one-member struct decides the register
        tPacket.p = pThis->tCurrent.pObject;
        const unsigned long long nAlphaSize = tPacket.p->nAlphaSize;
        pThis->bAlpha = nAlphaSize != 0;
        if (nAlphaSize)
            bGood = pThis->tTexture.Decode(tPacket.p->pColor, tPacket.p->nColorSize, tPacket.p->pAlpha, tPacket.p->nAlphaSize);
        else
            bGood = DecodeColor(&pThis->tTexture, tPacket.p->pColor, tPacket.p->nColorSize);
        QueryPerformanceCounter(&nCounter);
        pThis->nDecoded = ToNanoseconds(nCounter);
    }
    return !bGood * 2;
}
