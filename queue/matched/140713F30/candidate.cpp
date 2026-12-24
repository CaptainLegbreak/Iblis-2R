struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
typedef void(*FreeHook_1406FD790)(void*);
extern FreeHook_1406FD790 g_0000000141E09438; // 0x0000000141E09438

inline void FreeMemory_140713F30(void* pMemory)
{
    FreeHook_1406FD790 pfnRelease = g_0000000141E09438;
    if (pfnRelease)
        pfnRelease(pMemory);
    else
        sub_0000000140B3AC60()->Free(pMemory);
}

struct Buffer_140713F30
{
    void* pData;
    unsigned long long nSize;

    void Release()
    {
        FreeMemory_140713F30(pData);
        pData = nullptr;
        nSize = 0;
    }
};

struct OptionalBuffer_140713F30
{
    void* pData;
    char aUnk08[0x18];
    bool bSet;
    char aPad21[7];

    void Release()
    {
        if (bSet)
        {
            FreeMemory_140713F30(pData);
            pData = nullptr;
        }
    }
};

struct Buffers_140713F30
{
    Buffer_140713F30 tFirst;                // 0x00
    Buffer_140713F30 tSecond;               // 0x10
    char aUnk20[0x10];
    OptionalBuffer_140713F30 tOpt30;        // 0x30
    OptionalBuffer_140713F30 tOpt58;        // 0x58
    OptionalBuffer_140713F30 tOpt80;        // 0x80
    OptionalBuffer_140713F30 tOptA8;        // 0xA8
};

// Frees the two buffers and each optional buffer that is set. (__restrict reproduces the original scheduling: the
// second free hook load sits above the first buffer's clearing stores.)
// 0x0000000140713F30
void sub_0000000140713F30(Buffers_140713F30* __restrict pBuffers)
{
    pBuffers->tFirst.Release();
    pBuffers->tSecond.Release();
    pBuffers->tOpt80.Release();
    pBuffers->tOpt58.Release();
    pBuffers->tOpt30.Release();
    pBuffers->tOptA8.Release();
}
