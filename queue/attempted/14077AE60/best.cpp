typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50

struct SYSTEM_INFO_000000014077AE60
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
extern "C" __declspec(dllimport) void __stdcall GetSystemInfo(SYSTEM_INFO_000000014077AE60* lpSystemInfo);

extern const char g_0000000141669590[];   // 0x0000000141669590

struct Memory_000000014077AE60
{
    const void* pVtbl;                      // 0x00
    void* aSlots[6] = {};                   // 0x08
    void* pMinAddress = nullptr;            // 0x38
    void* pMaxAddress = nullptr;            // 0x40

    Memory_000000014077AE60() : pVtbl(g_0000000141669590)
    {
        SYSTEM_INFO_000000014077AE60 tInfo;
        GetSystemInfo(&tInfo);
        pMinAddress = tInfo.lpMinimumApplicationAddress;
        pMaxAddress = tInfo.lpMaximumApplicationAddress;
    }
};

struct IMemory_000000014077AE60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Init();                    // 0x20
};

struct Setup_000000014077AE60
{
    char aUnk00[0x90];
    Memory_000000014077AE60* pMemory;       // 0x90
};

extern Memory_000000014077AE60* g_0000000141CFAEE8;   // 0x0000000141CFAEE8
extern bool g_0000000141E0ABBE;   // 0x0000000141E0ABBE

// Installs the memory interface: the one the setup supplies, or a new default one (address range from GetSystemInfo)
// that is then initialised. False only when the allocation fails.
// 0x000000014077AE60
bool sub_000000014077AE60(void* pUnused, Setup_000000014077AE60* pSetup)
{
    if (pSetup->pMemory)
    {
        g_0000000141CFAEE8 = pSetup->pMemory;
        return true;
    }
    void* pBlock = g_0000000141CF8060 ? g_0000000141CF8060(0x48, 8, 0) : sub_0000000140771E50(0x48, 8, 0);
    g_0000000141E0ABBE = true;
    Memory_000000014077AE60* pMemory = static_cast<Memory_000000014077AE60*>(pBlock);
    g_0000000141CFAEE8 = pMemory;
    if (!pMemory)
        return false;
    new (pMemory) Memory_000000014077AE60();
    reinterpret_cast<IMemory_000000014077AE60*>(pMemory)->Init();
    return true;
}
