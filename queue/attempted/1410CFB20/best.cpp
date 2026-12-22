struct Params_1410CFB20;
typedef void (*Kernel_1410CFB20)(const Params_1410CFB20* pParams);

// The kernels: [four components][aligned 16-byte rows][without the extra input].
extern Kernel_1410CFB20 const g_00000001416D29A0[2][2][2];   // 0x00000001416D29A0

// The source surface description.
struct Source_1410CFB20
{
    unsigned long long pData;               // 0x00
    unsigned int nPad08;                    // 0x08
    unsigned int nPitch;                    // 0x0C
};

// An optional extra input.
struct Extra_1410CFB20
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nPad0C;                    // 0x0C
};

struct Params_1410CFB20
{
    unsigned long long pData;               // 0x00
    unsigned int nPitch;                    // 0x08
    unsigned int nPad0C;
    Extra_1410CFB20 tExtra;                 // 0x10
    void* pDest;                            // 0x20
    unsigned int nWidth;                    // 0x28
};

// The kernel and what it runs on.
struct Job_1410CFB20
{
    const Params_1410CFB20* pParams;        // 0x00
    Kernel_1410CFB20 pfnKernel;             // 0x08
};

struct Pool_1410CFB20
{
    void sub_0000000141055470(unsigned int nRows, const Job_1410CFB20* pJob);   // 0x0000000141055470
    void sub_00000001410CFB20(int nLayout, unsigned int nWidth, unsigned int nHeight, void* pDest, const Source_1410CFB20* pSource,
                              const Extra_1410CFB20* pExtra);
};

// Runs the conversion kernel that fits the layout over the rows: three-wide rows count a third as many rows of three
// times the width, other layouts skip two edge rows.
// 0x00000001410CFB20
void Pool_1410CFB20::sub_00000001410CFB20(int nLayout, unsigned int nWidth, unsigned int nHeight, void* pDest,
                                          const Source_1410CFB20* pSource, const Extra_1410CFB20* pExtra)
{
    unsigned int nComponents = nWidth;
    unsigned int nRows;
    if (nLayout == 1)
    {
        nWidth = nWidth * 3;
        nRows = nHeight / 3;
    }
    else
        nRows = nHeight - 2;
    unsigned long long pData = pSource->pData;
    unsigned int nPitch = pSource->nPitch;
    unsigned long long nMisalign = pData & 0xF;
    bool bNoExtra = !(pExtra->pData && pExtra->nCount);
    Params_1410CFB20 tParams;
    tParams.pData = pData;
    tParams.nPitch = nPitch;
    tParams.tExtra = *pExtra;
    tParams.pDest = pDest;
    tParams.nWidth = nWidth;
    bool bAligned = (nMisalign == 0) & (nPitch == 0x10);
    Job_1410CFB20 tJob;
    tJob.pParams = &tParams;
    tJob.pfnKernel = g_00000001416D29A0[nComponents == 4][bAligned][bNoExtra];
    sub_0000000141055470(nRows, &tJob);
}
