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

inline IAllocator* GetAllocator_1412A21F0()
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
        GetAllocator_1412A21F0()->Free(pMemory);
    }
};

struct Owned_1412A21F0
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_00000001417F1000[];   // 0x00000001417F1000
// iblis: differs the verified tree declares this vtable as void*[]; the class stores it as const char[]
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct Deletable_0000000141197260
{
    virtual ~Deletable_0000000141197260();
};
struct Message_1412A21F0;
extern Message_1412A21F0* default_instance_;   // 0x0000000141E10468
// iblis: differs this unit names the shared default instance by its own message type
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Base_1412A21F0
{
    const void* pVtbl;                      // 0x00
    char aMetadata[0x10];                   // 0x08

    ~Base_1412A21F0()
    {
        sub_0000000140A7CCF0(aMetadata);
        pVtbl = g_000000014176C5F0;
    }
};

struct Message_1412A21F0 : Base_1412A21F0
{
    Owned_1412A21F0* pOwned18;              // 0x18
    ProtoString_1413B9650* pString20;       // 0x20
};

// 0x00000001412A21F0
Message_1412A21F0* sub_00000001412A21F0(Message_1412A21F0* pMessage, unsigned int nFlags)
{
    if (pMessage->pString20 != g_0000000141DEAF58)
    {
        pMessage->pVtbl = g_00000001417F1000;
        delete pMessage->pString20;
    }
    else
        pMessage->pVtbl = g_00000001417F1000;
    if (reinterpret_cast<Deletable_0000000141197260*>(pMessage) != reinterpret_cast<Deletable_0000000141197260*>(default_instance_))
    {
        if (pMessage->pOwned18)
            pMessage->pOwned18->DeletingDestructor(1);
    }
    pMessage->Base_1412A21F0::~Base_1412A21F0();
    if (nFlags & 1)
        GetAllocator_1412A21F0()->Free(pMessage);
    return pMessage;
}
