typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Object_1409568A0;
struct Object_1409568A0
{
    ~Object_1409568A0();   // 0x00000001409577F0
};
extern const char g_00000001416745D0[];   // 0x00000001416745D0

struct Object_140953EF0
{
    const void* pVtbl;          // 0x000
    char _unk008[0x1b8];        // 0x008
    void* pOwned;               // 0x1c0
    long long nSize;            // 0x1c8
    long long nCapacity;        // 0x1d0
    void* _unk1d8[2];           // 0x1d8
    void* pBuffer;              // 0x1e8
};

// 0x0000000140953EF0
void sub_0000000140953EF0(Object_140953EF0* pThis)
{
    pThis->pVtbl = g_00000001416745D0;
    if (pThis->pBuffer)
    {
        if (g_0000000141CF8068)
            g_0000000141CF8068(pThis->pBuffer, 0);
        else
            sub_0000000140771F10(pThis->pBuffer, 0);
        pThis->pBuffer = 0;
    }
    if (pThis->nCapacity >= 0)
    {
        void* pOwned = pThis->pOwned;
        sub_0000000140B3AC60()->Free(pOwned);
        pThis->pOwned = 0;
    }
    (reinterpret_cast<Object_1409568A0*>(pThis))->~Object_1409568A0();
}
