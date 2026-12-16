// Moves the committed boundary of a reserved region that grows downward: commits the pages below the old boundary or
// decommits those above it. Returns 0, or -1 when the address is outside the region or the call fails.
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* lpAddress, unsigned long long dwSize, unsigned long flAllocationType, unsigned long flProtect);
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* lpAddress, unsigned long long dwSize, unsigned long dwFreeType);

extern unsigned long long g_0000000141E105A8;   // 0x0000000141E105A8

struct Region_1412E7CB0
{
    void* pUnk00;                           // 0x00
    unsigned long long nEnd;                // 0x08
    unsigned long long nCommitted;          // 0x10
    unsigned long long nBase;               // 0x18
};

// 0x00000001412E7CB0
long long sub_00000001412E7CB0(Region_1412E7CB0* pRegion, unsigned long long nAddress)
{
    if (nAddress < pRegion->nBase || nAddress >= pRegion->nEnd)
        return -1;
    unsigned long long nMask = ~g_0000000141E105A8;
    unsigned long long nNew = nAddress & nMask;
    unsigned long long nOld = pRegion->nCommitted & nMask;
    if (nNew != nOld)
    {
        if (nNew < nOld)
        {
            if (!VirtualAlloc((void*)nNew, nOld - nNew, 0x1000, 4))
                return -1;
        }
        else if (!VirtualFree((void*)nOld, nNew - nOld, 0x4000))
            return -1;
    }
    pRegion->nCommitted = nAddress;
    return 0;
}
