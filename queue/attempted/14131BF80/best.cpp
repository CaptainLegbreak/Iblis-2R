// iblis: std:c++17
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Registry_14131BF80
{
    void* aSlots[6];            // 0x00
    void* pExtra;               // 0x30

    Registry_14131BF80()
    {
        pExtra = 0;
        memset(aSlots, 0, sizeof(aSlots));
    }
    ~Registry_14131BF80();      // 0x00000001415DAC60
};

// 0x000000014131BF80
Registry_14131BF80* sub_000000014131BF80()
{
    static Registry_14131BF80 s_tRegistry;
    return &s_tRegistry;
}
