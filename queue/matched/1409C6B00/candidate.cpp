typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Object_1409C94B0;
struct Object_1409C94B0
{
    ~Object_1409C94B0();   // 0x00000001409CA400
};
extern const char g_00000001417617F8[];   // 0x00000001417617F8

struct Object_1409C6B00
{
    const void* pVtbl;          // 0x000
    char _unk008[0x1b8];        // 0x008
    void* pOwned;               // 0x1c0
    long long nSize;            // 0x1c8
    long long nCapacity;        // 0x1d0
    void* _unk1d8[2];           // 0x1d8
    void* pBuffer;              // 0x1e8
};

// 0x00000001409C6B00
void sub_00000001409C6B00(Object_1409C6B00* pThis)
{
    pThis->pVtbl = g_00000001417617F8;
    if (pThis->pBuffer)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(pThis->pBuffer, 0);
        else
            sub_00000001407E3030(pThis->pBuffer, 0);
        pThis->pBuffer = 0;
    }
    if (pThis->nCapacity >= 0)
    {
        void* pOwned = pThis->pOwned;
        sub_0000000140BB4BD0()->Free(pOwned);
        pThis->pOwned = 0;
    }
    (reinterpret_cast<Object_1409C94B0*>(pThis))->~Object_1409C94B0();
}
