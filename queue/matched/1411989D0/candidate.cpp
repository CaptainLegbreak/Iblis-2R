struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

inline IAllocator* GetAllocator_1411989D0()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct ProtoString_1413B9650
{
    char* pData;   // 0x00
    long long nSize;   // 0x08
    long long nCapacity;   // 0x10

    ~ProtoString_1413B9650()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }

    static void operator delete(void* pMemory)
    {
        GetAllocator_1411989D0()->Free(pMemory);
    }
};

struct Owned_1411989D0
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_00000001417CCF50[];   // 0x00000001417CCF50
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct Deletable_0000000141197260
{
    virtual ~Deletable_0000000141197260();
};
extern Deletable_0000000141197260* g_0000000141E0F988;   // 0x0000000141E0F988
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Base_1411989D0
{
    const void* pVtbl;                      // 0x00
    char aMetadata[0x10];                   // 0x08

    ~Base_1411989D0()
    {
        sub_0000000140A7CCF0(aMetadata);
        pVtbl = g_000000014176C5F0;
    }
};

struct Message_1411989D0 : Base_1411989D0
{
    ProtoString_1413B9650* pString18;       // 0x18
    Owned_1411989D0* pOwned20;              // 0x20
};

// 0x00000001411989D0
Message_1411989D0* sub_00000001411989D0(Message_1411989D0* pMessage, unsigned int nFlags)
{
    // non-original: the class's vtable store, written once per branch so it stays after the first string check
    if (pMessage->pString18 != g_0000000141DEAF58)
    {
        pMessage->pVtbl = g_00000001417CCF50;
        delete pMessage->pString18;
    }
    else
        pMessage->pVtbl = g_00000001417CCF50;
    if (reinterpret_cast<Deletable_0000000141197260*>(pMessage) != g_0000000141E0F988)
    {
        if (pMessage->pOwned20)
            pMessage->pOwned20->DeletingDestructor(1);
    }
    pMessage->Base_1411989D0::~Base_1411989D0();
    if (nFlags & 1)
        GetAllocator_1411989D0()->Free(pMessage);
    return pMessage;
}
