// mutable_ accessor of a sub-message field: marks it present and creates the sub-message on first use.
typedef unsigned long long size_t;
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

extern const char g_0000000141821848[];   // 0x0000000141821848

struct Sub_00000001415283F0
{
    const void* pVTable;            // 0x00
    char* pData;                    // 0x08
    unsigned long long nCount;      // 0x10
    long long nCapacity;            // 0x18 (negative: storage not owned)
    char aInline[16];               // 0x20
    unsigned aHasBits[1];           // 0x30
    int nCachedSize;                // 0x34
    int n38;                        // 0x38
    int n3C;                        // 0x3C
    int n40;                        // 0x40
    int n44;                        // 0x44
    Sub_00000001415283F0()
        : pVTable(g_0000000141821848), pData(aInline), nCount(0), nCapacity((long long)0x800000000000000FULL)
    {
        *pData = 0;
        nCachedSize = 0;
        n38 = 0;
        n3C = 0;
        n40 = 0;
        n44 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
};

struct Message_00000001415283F0
{
    char pad00[0x30];
    unsigned aHasBits[1];                   // 0x30
    char pad34[0x74];
    Sub_00000001415283F0* pSub;             // 0xA8
};

// 0x00000001415283F0
Sub_00000001415283F0* sub_00000001415283F0(Message_00000001415283F0* pThis)
{
    pThis->aHasBits[0] |= 0x100000u;
    if (pThis->pSub == 0)
    {
        void* pMemory = GetAllocator()->Allocate(sizeof(Sub_00000001415283F0), 0x10);
        pThis->pSub = pMemory ? new (pMemory) Sub_00000001415283F0() : 0;
    }
    return pThis->pSub;
}
