struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

extern const char g_00000001418000F0[];   // 0x00000001418000F0

struct String_141410070
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_141410070()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Base_141410070
{
    const void* pVtbl;              // 0x00
    explicit Base_141410070(const void* p) : pVtbl(p) {}
};

#pragma pack(push, 4)
struct Object_141410070 : Base_141410070
{
    String_141410070 tName;         // 0x08
    int n30;                        // 0x30
    unsigned long long n34;         // 0x34
    unsigned long long n3C;         // 0x3C

    Object_141410070()
        : Base_141410070(g_00000001418000F0)
    {
        n34 = 0;
        n3C = 0;
        n30 = 0;
    }
};
#pragma pack(pop)

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// 0x0000000141410070
Object_141410070* sub_0000000141410070()
{
    void* pMemory = GetAllocator()->Alloc(0x48, 0x10);
    return new (pMemory) Object_141410070;
}
