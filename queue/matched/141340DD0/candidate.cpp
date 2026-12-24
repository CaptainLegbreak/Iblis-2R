struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator_141340DD0()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct ProtoString_14132B2C0
{
    char* pData;   // 0x00
    long long nSize;   // 0x08
    long long nCapacity;   // 0x10

    ~ProtoString_14132B2C0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }

    static void operator delete(void* pMemory)
    {
        GetAllocator_141340DD0()->Free(pMemory);
    }
};

extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern const char g_0000000141719360[];   // 0x0000000141719360
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
void sub_00000001406D70E0(void* pMember);   // 0x00000001406D70E0
// iblis: differs the verified definition is the member destructor Array_1406D70E0::~Array_1406D70E0(); the call here passes the member address as a plain pointer

struct Member38_141340DD0
{
    char aData[0x18];
    ~Member38_141340DD0() { sub_00000001406D70E0(this); }
};

struct Base_141340DD0
{
    const void* pVtbl;                      // 0x00
    char* pUnknown;                         // 0x08
    long long nUnknownSize;                 // 0x10
    long long nUnknownCapacity;             // 0x18

    ~Base_141340DD0()
    {
        if (nUnknownCapacity >= 0)
        {
            void* pMemory = pUnknown;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pVtbl = g_000000014167F0C8;
    }
};

struct Message_141340DD0 : Base_141340DD0
{
    char pad20[0x18];                       // 0x20
    Member38_141340DD0 tMember38;           // 0x38
    ProtoString_14132B2C0* pString50;       // 0x50
    ProtoString_14132B2C0* pString58;       // 0x58

    ~Message_141340DD0()
    {
        pVtbl = g_0000000141719360;
        if (pString50 != g_0000000141CFBD30)
            delete pString50;
        if (pString58 != g_0000000141CFBD30)
            delete pString58;
    }
};

// 0x0000000141340DD0
void sub_0000000141340DD0(Message_141340DD0* pMessage)
{
    pMessage->~Message_141340DD0();
}
