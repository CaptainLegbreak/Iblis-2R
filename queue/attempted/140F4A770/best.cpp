// Resets a bounds record: minimum to +infinity, maximum and the second point to their defaults, and the four
// buffers emptied (each freed through the free hook).
typedef void (*Free_0000000140808FE0)(void* pMemory, int nFlags);
extern Free_0000000140808FE0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

struct Vec3_140F502B0
{
    float x;
    float y;
    float z;
};
Vec3_140F502B0 sub_0000000140F502B0();   // 0x0000000140F502B0
// iblis: differs returned by value: the same hidden-pointer ABI as filling an out pointer, and no /GS cookie on the temporary

extern Vec3_140F502B0 g_0000000142621C00;   // 0x0000000142621C00
extern Vec3_140F502B0 g_0000000141D38150;   // 0x0000000141D38150

inline void Free_140F4A770(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Buffer_140F4A770
{
    void* pData;                // 0x00
    int nCount;                 // 0x08
    int nCapacity;              // 0x0C

    void Clear()
    {
        nCount = 0;
        if (pData)
        {
            Free_140F4A770(pData);
            pData = nullptr;
        }
        nCapacity = 0;
    }
};

struct Bounds_140F4A770
{
    Vec3_140F502B0 vMin;        // 0x00
    Vec3_140F502B0 vMax;        // 0x0C
    Buffer_140F4A770 tFirst;    // 0x18
    Buffer_140F4A770 tSecond;   // 0x28
    Vec3_140F502B0 vPoint;      // 0x38
    char pad44[4];
    Buffer_140F4A770 tThird;    // 0x48
    Buffer_140F4A770 tFourth;   // 0x58
    int nTail;                  // 0x68
};

// 0x0000000140F4A770
void sub_0000000140F4A770(Bounds_140F4A770* pThis)
{
    pThis->vMin = sub_0000000140F502B0();
    pThis->vMax = g_0000000142621C00;
    pThis->tFirst.Clear();
    pThis->tSecond.Clear();
    pThis->vPoint = g_0000000141D38150;
    pThis->tThird.Clear();
    pThis->tFourth.Clear();
    pThis->nTail = 0;
}
