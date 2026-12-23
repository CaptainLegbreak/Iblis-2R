// iblis: fp:fast
#include <atomic>

struct Stream_140F6AD80
{
    unsigned char* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    char unk0x10[0x08];
};
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the hook at 0x141DE7278 is called the same way: the block and a flag word

struct Buffer_140F6AD80
{
    virtual void* Destroy(int nFlags);      // 0x00
    std::atomic<int> nRefs;                 // 0x08
    char unk0x0C[0x4];
    unsigned int nCount;                    // 0x10
    unsigned int nCapacity;                 // 0x14
    char unk0x18[0x10];
    Stream_140F6AD80* pStreams;             // 0x28
    unsigned int nStreams;                  // 0x30

    void AddRef() { ++nRefs; }
    __forceinline void Release()
    {
        if (nRefs-- == 1)
            Delete(this);
    }
    static __forceinline void Delete(Buffer_140F6AD80* p)
    {
        p->Destroy(0);
        if (p)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
    void SetCount(unsigned int n)
    {
        nCount = n;
        for (unsigned int i = 0; i < nStreams; ++i)
            pStreams[i].nCount = n;
    }
    unsigned int GetRoom() const { return nCapacity - nCount; }
};
bool sub_0000000140F6AD80(Buffer_140F6AD80* pThis, const Buffer_140F6AD80* pSource, unsigned int nFirst, unsigned int nCount);   // 0x0000000140F6AD80

struct BufferPtr
{
    Buffer_140F6AD80* p;

    __forceinline BufferPtr(Buffer_140F6AD80* pNew) : p(pNew) { p->AddRef(); }
    __forceinline BufferPtr(const BufferPtr& t) : p(t.p) { p->AddRef(); }
    __forceinline ~BufferPtr() { p->Release(); }
};
inline unsigned int Min(unsigned int a, unsigned int b) { return a < b ? a : b; }
__forceinline void Append(Buffer_140F6AD80* pTo, BufferPtr tFrom, unsigned int nFirst)
{
    const unsigned int nWanted = tFrom.p->nCount - nFirst;
    const unsigned int nRoom = pTo->GetRoom();
    const unsigned int n = nWanted >= nRoom ? nRoom : nWanted;
    if (n)
    {
        const BufferPtr tHold(tFrom);
        sub_0000000140F6AD80(pTo, tHold.p, nFirst, n);
    }
}

struct Owner_140F4E680
{
    char unk0x000[0x200];
    Buffer_140F6AD80** ppBuffers;           // 0x200
    unsigned int nBuffers;                  // 0x208
    char unk0x20C[0x30];
    std::atomic<int> bPack;                      // 0x23C

    void sub_0000000140F4E680();
};

// Moves the elements of up to 16 buffers less than three quarters full into the room of the others.
// 0x0000000140F4E680
void Owner_140F4E680::sub_0000000140F4E680()
{
    if (!bPack)
        return;
    unsigned int nLeft = 16;
    for (unsigned int i = nBuffers; i;)
    {
        Buffer_140F6AD80* const pFrom = ppBuffers[--i];
        if (!pFrom->nCount || !((float)pFrom->nCount / (float)pFrom->nCapacity < 0.75f))
            continue;
        for (unsigned int j = 0; j < nBuffers; ++j)
        {
            unsigned int nCount = pFrom->nCount;
            if (!nCount)
                break;
            Buffer_140F6AD80* const pTo = ppBuffers[i];
            if (pTo == pFrom)
                continue;
            const unsigned int nRoom = pTo->GetRoom();
            if (nRoom < 16)
                continue;
            nCount -= nCount >= nRoom ? nRoom : nCount;
            Append(pTo, pFrom, nCount);
            pFrom->SetCount(nCount);
        }
        if (--nLeft == 0)
            break;
    }
}
