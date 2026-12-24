struct Params_14104B850;
typedef void (*Kernel_14104B850)(const Params_14104B850* pParams);

// The kernels: [four components][aligned 16-byte rows][without the extra input].
extern Kernel_14104B850 const g_00000001415EAA50[2][2][2];   // 0x00000001415EAA50

// The source surface description.
struct Source_14104B850
{
    unsigned long long pData;               // 0x00
    unsigned int nPad08;                    // 0x08
    unsigned int nPitch;                    // 0x0C
};

// An optional extra input.
struct Extra_14104B850
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nPad0C;                    // 0x0C
};

struct Params_14104B850
{
    unsigned long long pData;               // 0x00
    unsigned int nPitch;                    // 0x08
    unsigned int nPad0C;
    Extra_14104B850 tExtra;                 // 0x10
    void* pDest;                            // 0x20
    unsigned int nWidth;                    // 0x28
};

// The kernel and what it runs on.
struct Job_14104B850
{
    const Params_14104B850* pParams;        // 0x00
    Kernel_14104B850 pfnKernel;             // 0x08
};

struct Pool_14104B850
{
    void sub_0000000140FD11A0(unsigned int nRows, const Job_14104B850* pJob);   // 0x0000000140FD11A0
    void sub_000000014104B850(int nLayout, unsigned int nWidth, unsigned int nHeight, void* pDest, const Source_14104B850* pSource,
                              const Extra_14104B850* pExtra);
};

// Runs the conversion kernel that fits the layout over the rows: three-wide rows count a third as many rows of three
// times the width, other layouts skip two edge rows.
// 0x000000014104B850
void Pool_14104B850::sub_000000014104B850(int nLayout, unsigned int nWidth, unsigned int nHeight, void* pDest,
                                          const Source_14104B850* pSource, const Extra_14104B850* pExtra)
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
    Params_14104B850 tParams;
    tParams.pData = pData;
    tParams.nPitch = nPitch;
    tParams.tExtra = *pExtra;
    tParams.pDest = pDest;
    tParams.nWidth = nWidth;
    bool bAligned = (nMisalign == 0) & (nPitch == 0x10);
    Job_14104B850 tJob;
    tJob.pParams = &tParams;
    tJob.pfnKernel = g_00000001415EAA50[nComponents == 4][bAligned][bNoExtra];
    sub_0000000140FD11A0(nRows, &tJob);
}
