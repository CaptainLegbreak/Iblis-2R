extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
typedef unsigned long long size_t;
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

void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280

extern void* g_00000001418210E0[];   // 0x00000001418210E0

struct InlineString14151FA80
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};

struct Message_14151FA80
{
    const void* pVTable;                // 0x00
    InlineString14151FA80 Name;         // 0x08
    int n30;                            // 0x30
    int n34;                            // 0x34
    int n38;                            // 0x38
    int n3C;                            // 0x3C

    Message_14151FA80()
    {
        Name.nSize = 0;
        pVTable = (const void*)g_00000001418210E0;
        char* pBuffer = Name.pBuffer;
        Name.pData = pBuffer;
        Name.nCapacity = 0x800000000000000Full;
        Name.pData[0] = 0;
        n34 = 0;
        n38 = 0;
        n3C = 0;
        memset(&n30, 0, sizeof(n30));
    }
};

// Allocates a new message from the default allocator and constructs it (no shared-defaults call).
// 0x000000014151FA80
Message_14151FA80* sub_000000014151FA80()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Message_14151FA80), 0x10);
    return pMemory ? new (pMemory) Message_14151FA80() : nullptr;
}
