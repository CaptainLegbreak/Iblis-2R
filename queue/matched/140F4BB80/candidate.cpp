struct Layout_140F4BB80
{
    void* pData;             // 0x00
    unsigned int nCount;     // 0x08
    unsigned int nStride;    // 0x0C, 0 means the default of 12
};

struct Value_140F4BB80
{
    void* pLow;
    void* pHigh;
};

void sub_0000000140FDA100(Layout_140F4BB80* pLayout, Value_140F4BB80* pValue);   // 0x0000000140FDA100

// Fills the layout's elements with the value, defaulting the stride to 12 bytes.
// 0x0000000140F4BB80
void sub_0000000140F4BB80(const Layout_140F4BB80* pLayout, const Value_140F4BB80* pValue)
{
    const unsigned int nStride = pLayout->nStride ? pLayout->nStride : 12;
    Layout_140F4BB80 tLayout;
    tLayout.pData = pLayout->pData;
    tLayout.nCount = pLayout->nCount;
    tLayout.nStride = nStride;
    Value_140F4BB80 tValue = *pValue;
    sub_0000000140FDA100(&tLayout, &tValue);
}
