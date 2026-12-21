typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70

struct SYSTEM_INFO_00000001407EBF80
{
    unsigned short wProcessorArchitecture;
    unsigned short wReserved;
    unsigned int dwPageSize;
    void* lpMinimumApplicationAddress;      // 0x08
    void* lpMaximumApplicationAddress;      // 0x10
    unsigned long long dwActiveProcessorMask;
    unsigned int dwNumberOfProcessors;
    unsigned int dwProcessorType;
    unsigned int dwAllocationGranularity;
    unsigned short wProcessorLevel;
    unsigned short wProcessorRevision;
};
extern "C" __declspec(dllimport) void __stdcall GetSystemInfo(SYSTEM_INFO_00000001407EBF80* lpSystemInfo);

extern const char g_00000001417566C0[];   // 0x00000001417566C0

struct Memory_00000001407EBF80
{
    const void* pVtbl;                      // 0x00
    void* aSlots[6] = {};                   // 0x08
    void* pMinAddress = nullptr;            // 0x38
    void* pMaxAddress = nullptr;            // 0x40

    Memory_00000001407EBF80() : pVtbl(g_00000001417566C0)
    {
        SYSTEM_INFO_00000001407EBF80 tInfo;
        GetSystemInfo(&tInfo);
        pMinAddress = tInfo.lpMinimumApplicationAddress;
        pMaxAddress = tInfo.lpMaximumApplicationAddress;
    }
};

struct IMemory_00000001407EBF80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Init();                    // 0x20
};

struct Setup_00000001407EBF80
{
    char aUnk00[0x90];
    Memory_00000001407EBF80* pMemory;       // 0x90
};

extern Memory_00000001407EBF80* g_0000000141DEA0F8;   // 0x0000000141DEA0F8
extern bool g_0000000141EF9E2E;   // 0x0000000141EF9E2E

// Installs the memory interface: the one the setup supplies, or a new default one (address range from GetSystemInfo)
// that is then initialised. False only when the allocation fails.
// 0x00000001407EBF80
bool sub_00000001407EBF80(void* pUnused, Setup_00000001407EBF80* pSetup)
{
    if (pSetup->pMemory)
    {
        g_0000000141DEA0F8 = pSetup->pMemory;
        return true;
    }
    void* pBlock = g_0000000141DE7268 ? g_0000000141DE7268(0x48, 8, 0) : sub_00000001407E2F70(0x48, 8, 0);
    g_0000000141EF9E2E = true;
    Memory_00000001407EBF80* pMemory = static_cast<Memory_00000001407EBF80*>(pBlock);
    g_0000000141DEA0F8 = pMemory;
    if (!pMemory)
        return false;
    new (pMemory) Memory_00000001407EBF80();
    reinterpret_cast<IMemory_00000001407EBF80*>(pMemory)->Init();
    return true;
}
