struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
typedef void(*FreeHook_14076D490)(void*);
extern FreeHook_14076D490 g_0000000141EF86A0; // 0x0000000141EF86A0

inline void FreeMemory_140781680(void* pMemory)
{
    FreeHook_14076D490 pfnRelease = g_0000000141EF86A0;
    if (pfnRelease)
        pfnRelease(pMemory);
    else
        sub_0000000140BB4BD0()->Free(pMemory);
}

struct Buffer_140781680
{
    void* pData;
    unsigned long long nSize;

    void Release()
    {
        FreeMemory_140781680(pData);
        pData = nullptr;
        nSize = 0;
    }
};

struct OptionalBuffer_140781680
{
    void* pData;
    char aUnk08[0x18];
    bool bSet;
    char aPad21[7];

    void Release()
    {
        if (bSet)
        {
            FreeMemory_140781680(pData);
            pData = nullptr;
        }
    }
};

struct Buffers_140781680
{
    Buffer_140781680 tFirst;                // 0x00
    Buffer_140781680 tSecond;               // 0x10
    char aUnk20[0x10];
    OptionalBuffer_140781680 tOpt30;        // 0x30
    OptionalBuffer_140781680 tOpt58;        // 0x58
    OptionalBuffer_140781680 tOpt80;        // 0x80
    OptionalBuffer_140781680 tOptA8;        // 0xA8
};

// Frees the two buffers and each optional buffer that is set. (__restrict reproduces the original scheduling: the
// second free hook load sits above the first buffer's clearing stores.)
// 0x0000000140781680
void sub_0000000140781680(Buffers_140781680* __restrict pBuffers)
{
    pBuffers->tFirst.Release();
    pBuffers->tSecond.Release();
    pBuffers->tOpt80.Release();
    pBuffers->tOpt58.Release();
    pBuffers->tOpt30.Release();
    pBuffers->tOptA8.Release();
}
