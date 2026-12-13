struct Layout_140FCFE50
{
    void* pData;             // 0x00
    unsigned int nCount;     // 0x08
    unsigned int nStride;    // 0x0C, 0 means the default of 12
};

struct Value_140FCFE50
{
    void* pLow;
    void* pHigh;
};

void sub_000000014105E3D0(Layout_140FCFE50* pLayout, Value_140FCFE50* pValue);   // 0x000000014105E3D0

// Fills the layout's elements with the value, defaulting the stride to 12 bytes.
// 0x0000000140FCFE50
void sub_0000000140FCFE50(const Layout_140FCFE50* pLayout, const Value_140FCFE50* pValue)
{
    const unsigned int nStride = pLayout->nStride ? pLayout->nStride : 12;
    Layout_140FCFE50 tLayout;
    tLayout.pData = pLayout->pData;
    tLayout.nCount = pLayout->nCount;
    tLayout.nStride = nStride;
    Value_140FCFE50 tValue = *pValue;
    sub_000000014105E3D0(&tLayout, &tValue);
}
