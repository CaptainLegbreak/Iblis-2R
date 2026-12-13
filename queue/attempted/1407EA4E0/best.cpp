extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern const char g_0000000141755EA0[];   // 0x0000000141755EA0

struct Source_1407EA4E0
{
    void* p00;
    void* p08;
};

struct sub_00000001407EA4E0;
void sub_00000001407EA790(sub_00000001407EA4E0* pThis);   // 0x00000001407EA790

struct Base_1407EA4E0
{
    const void* pVtbl;
    int n08;
    void* p10;
    char* pBuffer;
    Source_1407EA4E0* pSource;
    int nIndex;
    void* p30;
    void* p38;
    char aBuffer[0x48];

    Base_1407EA4E0(Source_1407EA4E0* pSourceIn, void* p30In, void* p10In)
        : n08(0), p10(p10In), pBuffer(aBuffer), pSource(pSourceIn), nIndex(-1), p30(p30In),
          p38(pSourceIn ? pSourceIn->p08 : nullptr)
    {
        pVtbl = g_00000001417320E0;
    }
};

struct sub_00000001407EA4E0 : Base_1407EA4E0
{
    void* p88;

    sub_00000001407EA4E0(Source_1407EA4E0* pSourceIn, void* p30In, void* p10In);
};

// 0x00000001407EA4E0
sub_00000001407EA4E0::sub_00000001407EA4E0(Source_1407EA4E0* pSourceIn, void* p30In, void* p10In)
    : Base_1407EA4E0(pSourceIn, p30In, p10In)
{
    pVtbl = g_0000000141755EA0;
    sub_00000001407EA790(this);
    p88 = nullptr;
}
