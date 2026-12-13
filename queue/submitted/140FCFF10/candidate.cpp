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

void sub_0000000140FCCCF0(void* pContext, int nFlags, Argument_140FCFF10* pFirst, Argument_140FCFF10* pSecond);   // 0x0000000140FCCCF0

// Forwards the two descriptors to 0x140FCCCF0, tagged with formats 0x1F and 0x21.
// 0x0000000140FCFF10
void sub_0000000140FCFF10(const Descriptor_140FCFF10* pFirst, void* pContext, const Descriptor_140FCFF10* pSecond)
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
    sub_0000000140FCCCF0(pContext, 0, &tFirst, &tSecond);
}
