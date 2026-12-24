// Ported by tools/clone_port.py from the verified 0x0000000140FF50F0 (sub_0000000140FF50F0): the same code once relocations are masked.
// 0x0000000140FF50F0: clears the scratch buffer, resets the count, runs the pair cleanup, frees the scratch buffer again and releases the pair.

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called as the fallback of the two-argument free hook at g_141CF8068, so it takes the hook's signature here

struct Buffers_140E7C390
{
    void* pFirst;    // 0x00
    void* pSecond;   // 0x08
};
void sub_0000000140E7B090(Buffers_140E7C390* pThis);   // 0x0000000140E7B090
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
void sub_0000000140E7C390(Buffers_140E7C390* pThis);   // 0x0000000140E7C390
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

inline void FreeMemory_140FF50F0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Scratch_140FF50F0
{
    void* pData;                            // 0x00
    int nCapacity;                          // 0x08
    int nSize;                              // 0x0C

    void FreeData()
    {
        if (pData)
        {
            FreeMemory_140FF50F0(pData);
            pData = nullptr;
        }
    }

    void Clear()
    {
        nCapacity = 0;
        FreeData();
        nSize = 0;
    }
};

struct Owner_140FF50F0
{
    Buffers_140E7C390 tBuffers;             // 0x00
    char unk0x10[8];
    int nUsed;                              // 0x18
    char unk0x1C[4];
    Scratch_140FF50F0 tScratch;             // 0x20
};

// 0x0000000140E7AF60
void sub_0000000140E7AF60(Owner_140FF50F0* pThis)
{
    pThis->tScratch.Clear();
    pThis->nUsed = 0;
    sub_0000000140E7B090(&pThis->tBuffers);
    pThis->tScratch.FreeData();
    sub_0000000140E7C390(&pThis->tBuffers);
}
