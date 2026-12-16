typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

struct Buffer_140B86050
{
    void* pData;                     // 0x00
    void* pEnd;                      // 0x08
    void* pCapacity;                 // 0x10
    void* pExtra;                    // 0x18

    void Clear()
    {
        if (pData)
        {
            gpfn_0000000141997548(pData);
            pData = 0;
            pEnd = 0;
            pCapacity = 0;
            pExtra = 0;
        }
    }
};

struct Owner_140B86050
{
    char aUnk000[0x238];
    Buffer_140B86050 tFirst;         // 0x238
    Buffer_140B86050 tSecond;        // 0x258
};

// Frees both buffers through the free hook and clears them.
// 0x0000000140B86050
void sub_0000000140B86050(Owner_140B86050* pThis)
{
    pThis->tFirst.Clear();
    pThis->tSecond.Clear();
}
