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

inline IAllocator* GetAllocator_1413CF5A0()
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
        GetAllocator_1413CF5A0()->Free(pMemory);
    }
};

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_0000000141806680[];   // 0x0000000141806680
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
void sub_0000000140746DE0(void* pMember);   // 0x0000000140746DE0
// iblis: differs the verified definition is the member destructor Array_140746DE0::~Array_140746DE0(); the call here passes the member address as a plain pointer

struct Member38_1413CF5A0
{
    char aData[0x18];
    ~Member38_1413CF5A0() { sub_0000000140746DE0(this); }
};

struct Base_1413CF5A0
{
    const void* pVtbl;                      // 0x00
    char* pUnknown;                         // 0x08
    long long nUnknownSize;                 // 0x10
    long long nUnknownCapacity;             // 0x18

    ~Base_1413CF5A0()
    {
        if (nUnknownCapacity >= 0)
        {
            void* pMemory = pUnknown;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pVtbl = g_000000014176C5F0;
    }
};

struct Message_1413CF5A0 : Base_1413CF5A0
{
    char pad20[0x18];                       // 0x20
    Member38_1413CF5A0 tMember38;           // 0x38
    ProtoString_1413B9650* pString50;       // 0x50
    ProtoString_1413B9650* pString58;       // 0x58

    ~Message_1413CF5A0()
    {
        pVtbl = g_0000000141806680;
        if (pString50 != g_0000000141DEAF58)
            delete pString50;
        if (pString58 != g_0000000141DEAF58)
            delete pString58;
    }
};

// 0x00000001413CF5A0
void sub_00000001413CF5A0(Message_1413CF5A0* pMessage)
{
    pMessage->~Message_1413CF5A0();
}
