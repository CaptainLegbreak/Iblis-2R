typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8

struct Buffer_140B0C0E0
{
    void* pData;                     // 0x00
    void* pEnd;                      // 0x08
    void* pCapacity;                 // 0x10
    void* pExtra;                    // 0x18

    void Clear()
    {
        if (pData)
        {
            gpfn_00000001418A86E8(pData);
            pData = 0;
            pEnd = 0;
            pCapacity = 0;
            pExtra = 0;
        }
    }
};

struct Owner_140B0C0E0
{
    char aUnk000[0x238];
    Buffer_140B0C0E0 tFirst;         // 0x238
    Buffer_140B0C0E0 tSecond;        // 0x258
};

// Frees both buffers through the free hook and clears them.
// 0x0000000140B0C0E0
void sub_0000000140B0C0E0(Owner_140B0C0E0* pThis)
{
    pThis->tFirst.Clear();
    pThis->tSecond.Clear();
}
