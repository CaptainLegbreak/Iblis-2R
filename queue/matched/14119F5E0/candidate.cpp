struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

// A heap string; its characters are freed only when the capacity is not negative.
struct ProtoString_1413B9650
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~ProtoString_1413B9650()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
// The shared empty string.
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

extern const char g_00000001417CE890[];   // 0x00000001417CE890
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Owned_14119F5E0
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Message_14119F5E0;
// The message's default instance.
extern Message_14119F5E0* g_0000000141E0F9B0;   // 0x0000000141E0F9B0
// iblis: differs this unit's view of the message type; the other unit names it Message

inline void FreeProtoString(ProtoString_1413B9650* pOld)
{
    if (pOld != g_0000000141DEAF58 && pOld)
    {
        pOld->~ProtoString_1413B9650();
        GetAllocator()->Free(pOld);
    }
}

struct Message_14119F5E0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    char pad10[8];
    Owned_14119F5E0* pSub;                  // 0x18
    ProtoString_1413B9650* pFirst;          // 0x20
    ProtoString_1413B9650* pSecond;         // 0x28
    void* pBuffer;                          // 0x30
    char pad38[0x10];
    Array_140724520* pRepeatedDummy;        // 0x48 (address only)

    ~Message_14119F5E0();
};

// Frees both strings unless shared, deletes the submessage unless this is the default instance, then the repeated
// field, the buffer and the metadata member; the base vtable comes last.
// 0x000000014119F5E0
Message_14119F5E0::~Message_14119F5E0()
{
    pVtbl = (const void*)g_00000001417CE890;
    FreeProtoString(pFirst);
    FreeProtoString(pSecond);
    if (this != g_0000000141E0F9B0)
    {
        if (pSub)
            pSub->DeletingDestructor(1);
    }
    sub_0000000140724520(reinterpret_cast<Array_140724520*>(&pRepeatedDummy));
    void* pOld = pBuffer;
    IAllocator* pAllocator = GetAllocator();
    if (pOld)
        pAllocator->Free(pOld);
    sub_0000000140A7CCF0(&pMetadata);
    pVtbl = g_000000014176C5F0;
}
