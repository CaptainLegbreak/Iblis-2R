// Resets a bounds record: minimum to +infinity, maximum and the second point to their defaults, and the four
// buffers emptied (each freed through the free hook).
typedef void (*Free_0000000140797EC0)(void* pMemory, int nFlags);
extern Free_0000000140797EC0 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

struct Vec3_140ECBF80
{
    float x;
    float y;
    float z;
};
Vec3_140ECBF80 sub_0000000140ECBF80();   // 0x0000000140ECBF80
// iblis: differs returned by value: the same hidden-pointer ABI as filling an out pointer, and no /GS cookie on the temporary

extern Vec3_140ECBF80 g_00000001425320A0;   // 0x00000001425320A0
extern Vec3_140ECBF80 g_0000000141C48F70;   // 0x0000000141C48F70

inline void Free_140EC6440(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Buffer_140EC6440
{
    void* pData;                // 0x00
    int nCount;                 // 0x08
    int nCapacity;              // 0x0C

    void Clear()
    {
        nCount = 0;
        if (pData)
        {
            Free_140EC6440(pData);
            pData = nullptr;
        }
        nCapacity = 0;
    }
};

struct Bounds_140EC6440
{
    Vec3_140ECBF80 vMin;        // 0x00
    Vec3_140ECBF80 vMax;        // 0x0C
    Buffer_140EC6440 tFirst;    // 0x18
    Buffer_140EC6440 tSecond;   // 0x28
    Vec3_140ECBF80 vPoint;      // 0x38
    char pad44[4];
    Buffer_140EC6440 tThird;    // 0x48
    Buffer_140EC6440 tFourth;   // 0x58
    int nTail;                  // 0x68
};

// 0x0000000140EC6440
void sub_0000000140EC6440(Bounds_140EC6440* pThis)
{
    pThis->vMin = sub_0000000140ECBF80();
    pThis->vMax = g_00000001425320A0;
    pThis->tFirst.Clear();
    pThis->tSecond.Clear();
    pThis->vPoint = g_0000000141C48F70;
    pThis->tThird.Clear();
    pThis->tFourth.Clear();
    pThis->nTail = 0;
}
