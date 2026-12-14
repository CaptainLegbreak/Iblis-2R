struct alignas(16) Matrix_1407752B0
{
    float af[12];                           // 0x00
};

struct Block_1407752B0
{
    float af[8];
};

struct Source_1407752B0
{
    Block_1407752B0 tBlock;                 // 0x00
    int n20;                                // 0x20
    int n24;                                // 0x24
    short nIndex;                           // 0x28
};

struct Object_1407752B0
{
    Matrix_1407752B0 tFirst;                // 0x00
    Matrix_1407752B0 tSecond;               // 0x30
    Block_1407752B0 tBlock;                 // 0x60
    int n80;                                // 0x80
    int n84;                                // 0x84
    short n88;                              // 0x88
};

extern const Matrix_1407752B0 g_00000001416A9500;   // 0x00000001416A9500

// 0x00000001407752B0
void sub_00000001407752B0(Object_1407752B0* pThis, const Source_1407752B0* pSource, const short* pMap)
{
    pThis->tFirst = g_00000001416A9500;
    pThis->tSecond = g_00000001416A9500;
    pThis->tBlock = pSource->tBlock;
    pThis->n80 = pSource->n20;
    pThis->n84 = pSource->n24;
    if (pMap && pSource->nIndex != -1)
        pThis->n88 = pMap[pSource->nIndex];
    else
        pThis->n88 = -1;
}
