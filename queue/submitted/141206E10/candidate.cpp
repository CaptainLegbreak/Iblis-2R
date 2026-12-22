// Destructor of a protobuf message object: frees four owned strings and two owned subobjects.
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

inline IAllocator* GetAllocator()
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
    char* pData;
    long long nSize;
    long long nCapacity;
};

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

inline void DestroyString(ProtoString_1413B9650* text)
{
    if (text != g_0000000141DEAF58 && text)
    {
        if (text->nCapacity >= 0)
        {
            auto data = text->pData;
            sub_0000000140BB4BD0()->Free(data);
        }
        GetAllocator()->Free(text);
    }
}

struct Owned
{
    virtual void Destroy(unsigned int nFlags);
};

struct Object_141206E10
{
    char _unk0x00[0x18];
    Owned* p18;
    ProtoString_1413B9650* p20;
    ProtoString_1413B9650* p28;
    ProtoString_1413B9650* p30;
    char _unk0x38[0x10];
    Owned* p48;
    ProtoString_1413B9650* p50;
    ~Object_141206E10();
};

struct Deletable_0000000141206130
{
    virtual void Destroy(unsigned int nFlags);
};
extern Deletable_0000000141206130* default_instance_;   // 0x0000000141E0FE50

// 0x0000000141206E10
Object_141206E10::~Object_141206E10()
{
    DestroyString(p20);
    DestroyString(p28);
    DestroyString(p30);
    DestroyString(p50);
    if (this != reinterpret_cast<Object_141206E10*>(default_instance_))
    {
        if (p18)
            p18->Destroy(1);
        if (p48)
            p48->Destroy(1);
    }
}
