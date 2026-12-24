// Destructor of a protobuf message object: frees four owned strings and two owned subobjects.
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
    virtual void Slot1();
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

inline IAllocator* GetAllocator()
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
    char* pData;
    long long nSize;
    long long nCapacity;
};

extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

inline void DestroyString(ProtoString_14132B2C0* text)
{
    if (text != g_0000000141CFBD30 && text)
    {
        if (text->nCapacity >= 0)
        {
            auto data = text->pData;
            sub_0000000140B3AC60()->Free(data);
        }
        GetAllocator()->Free(text);
    }
}

struct Owned
{
    virtual void Destroy(unsigned int nFlags);
};

struct Object_1411825D0
{
    char _unk0x00[0x18];
    Owned* p18;
    ProtoString_14132B2C0* p20;
    ProtoString_14132B2C0* p28;
    ProtoString_14132B2C0* p30;
    char _unk0x38[0x10];
    Owned* p48;
    ProtoString_14132B2C0* p50;
    ~Object_1411825D0();
};

struct Deletable_00000001411818F0
{
    virtual void Destroy(unsigned int nFlags);
};
extern Deletable_00000001411818F0* Rank_default_instance_;   // 0x0000000141D20C20

// 0x00000001411825D0
Object_1411825D0::~Object_1411825D0()
{
    DestroyString(p20);
    DestroyString(p28);
    DestroyString(p30);
    DestroyString(p50);
    if (this != reinterpret_cast<Object_1411825D0*>(Rank_default_instance_))
    {
        if (p18)
            p18->Destroy(1);
        if (p48)
            p48->Destroy(1);
    }
}
