// A point as the callback takes it.
struct Point_14084C440
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};

// A strided array view: base, count, stride in bytes.
struct View_14084C440
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

typedef float (*Evaluate_14084C440)(const Point_14084C440* pPoint);
extern Evaluate_14084C440 g_0000000141EFC160;   // 0x0000000141EFC160
extern float g_0000000141D382A0;   // 0x0000000141D382A0

// Fills one float per source point: the installed evaluator's value, or the default when none is installed.
// 0x000000014084C440
void sub_000000014084C440(View_14084C440* pOut, const View_14084C440* pPoints)
{
    unsigned int i = 0;
    if (g_0000000141EFC160)
    {
        for (; i < pPoints->nCount; i++)
        {
            Point_14084C440 tPoint = *(const Point_14084C440*)(pPoints->pData + i * pPoints->nStride);
            *(float*)(pOut->pData + i * pOut->nStride) = g_0000000141EFC160(&tPoint);
        }
    }
    else
    {
        for (; i < pPoints->nCount; i++)
            *(float*)(pOut->pData + i * pOut->nStride) = g_0000000141D382A0;
    }
}
