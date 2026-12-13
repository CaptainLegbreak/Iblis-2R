struct Descriptor_140FCFF10
{
    void* pData;
    int nFirst;
    int nSecond;

    Descriptor_140FCFF10() {}
};

struct Argument_140FCFF10
{
    void* pData;      // 0x00
    int nFirst;       // 0x08
    int nSecond;      // 0x0C
    int nFormat;      // 0x10

    Argument_140FCFF10() {}
};

void sub_0000000140FCCCF0(void* pContext, long long nFlags, Argument_140FCFF10* pFirst, Argument_140FCFF10* pSecond);   // 0x0000000140FCCCF0
// iblis: differs this caller passes the flags in a full 64-bit register (mov rdx, r11), so the parameter is 64-bit; callers that pass 0 cannot show it

// Forwards the two descriptors to 0x140fcccf0 with the caller's flags, tagged with formats 0x1F and 0x21.
// 0x0000000140FCFEA0
void sub_0000000140FCFEA0(const Descriptor_140FCFF10* pFirst, void* pContext, const Descriptor_140FCFF10* pSecond, long long nFlags)
{
    Argument_140FCFF10 tFirst;
    Argument_140FCFF10 tSecond;
    tFirst.nFormat = 0x1F;
    tSecond.nFormat = 0x21;
    tFirst.pData = pFirst->pData;
    tFirst.nFirst = pFirst->nFirst;
    tFirst.nSecond = pFirst->nSecond;
    tSecond.pData = pSecond->pData;
    tSecond.nFirst = pSecond->nFirst;
    tSecond.nSecond = pSecond->nSecond;
    sub_0000000140FCCCF0(pContext, nFlags, &tFirst, &tSecond);
}
