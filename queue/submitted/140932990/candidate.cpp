// The scalar deleting destructor of an object derived from the two-base Object_14093C610: frees its buffer
// through the free hook, destroys its four members from last to first, runs the base destructor, then frees
// itself through the game allocator when asked.
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Object_14093C610
{
    char aData[0x348];
    ~Object_14093C610();   // 0x0000000140937710
};

struct Member_140EDFAB0
{
    char aData[0x170];
    ~Member_140EDFAB0();   // 0x0000000140EDFAB0
};

struct Loader_140EDBA60
{
    char aData[0xD8];
    ~Loader_140EDBA60();   // 0x0000000140EDBA60
};

struct Member_140932690
{
    char aData[0x258];
    ~Member_140932690();   // 0x0000000140932690
};

struct Member_140932740
{
    char aData[0x220];
    ~Member_140932740();   // 0x0000000140932740
};

extern const char g_000000014175D540[];   // 0x000000014175D540
extern const char g_000000014175CFB8[];   // 0x000000014175CFB8

struct Object_140932990
{
    const void* pVtbl;                      // 0x000
    const void* pBaseVtbl;                  // 0x008
    char unk0x010[0x348 - 0x010];
    Member_140EDFAB0 t348;                  // 0x348
    Loader_140EDBA60 tLoader;               // 0x4B8
    Member_140932690 t590;                  // 0x590
    Member_140932740 t7E8;                  // 0x7E8
    void* pBuffer;                          // 0xA08
};

// 0x0000000140932990
Object_140932990* sub_0000000140932990(Object_140932990* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_000000014175D540;
    pThis->pBaseVtbl = g_000000014175CFB8;
    if (pThis->pBuffer)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(pThis->pBuffer, 0);
        else
            sub_00000001407E3030(pThis->pBuffer, 0);
        pThis->pBuffer = nullptr;
    }
    pThis->t7E8.~Member_140932740();
    pThis->t590.~Member_140932690();
    pThis->tLoader.~Loader_140EDBA60();
    pThis->t348.~Member_140EDFAB0();
    reinterpret_cast<Object_14093C610*>(pThis)->~Object_14093C610();
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
