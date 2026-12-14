extern "C" void* memset(void* pDst, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Registry_140167190
{
    bool bReady;                     // 0x00
    void* pSlots[4];                 // 0x08

    Registry_140167190() { bReady = false; memset(pSlots, 0, sizeof(pSlots)); }
    ~Registry_140167190();
};

// Returns the process-wide registry, built empty on first use and destroyed at exit.
// 0x0000000140167190
Registry_140167190* sub_0000000140167190()
{
    static Registry_140167190 s_tRegistry;
    return &s_tRegistry;
}
