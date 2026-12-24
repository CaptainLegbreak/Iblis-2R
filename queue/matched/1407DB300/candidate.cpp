// A point as the callback takes it.
struct Point_1407DB300
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};

// A strided array view: base, count, stride in bytes.
struct View_1407DB300
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

typedef float (*Evaluate_1407DB300)(const Point_1407DB300* pPoint);
extern Evaluate_1407DB300 g_0000000141E0CEF0;   // 0x0000000141E0CEF0
extern float g_0000000141C490C0;   // 0x0000000141C490C0

// Fills one float per source point: the installed evaluator's value, or the default when none is installed.
// 0x00000001407DB300
void sub_00000001407DB300(View_1407DB300* pOut, const View_1407DB300* pPoints)
{
    unsigned int i = 0;
    if (g_0000000141E0CEF0)
    {
        for (; i < pPoints->nCount; i++)
        {
            Point_1407DB300 tPoint = *(const Point_1407DB300*)(pPoints->pData + i * pPoints->nStride);
            *(float*)(pOut->pData + i * pOut->nStride) = g_0000000141E0CEF0(&tPoint);
        }
    }
    else
    {
        for (; i < pPoints->nCount; i++)
            *(float*)(pOut->pData + i * pOut->nStride) = g_0000000141C490C0;
    }
}
