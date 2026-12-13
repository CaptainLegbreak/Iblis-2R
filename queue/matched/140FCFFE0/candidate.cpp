struct Descriptor_140FCFFE0
{
    void* pData;
    int nFirst;
    int nSecond;

    Descriptor_140FCFFE0() {}
};

struct Argument_140FCFFE0
{
    void* pData;      // 0x00
    int nFirst;       // 0x08
    int nSecond;      // 0x0C
    int nFormat;      // 0x10

    Argument_140FCFFE0() {}
};

void sub_0000000140FCD1C0(void* pContext, int nFlags, Argument_140FCFFE0* pFirst, Argument_140FCFFE0* pSecond);   // 0x0000000140FCD1C0

// Forwards the two descriptors to 0x140FCD1C0, tagged with formats 0x19 and 0x21.
// 0x0000000140FCFFE0
void sub_0000000140FCFFE0(const Descriptor_140FCFFE0* pFirst, void* pContext, const Descriptor_140FCFFE0* pSecond)
{
    Argument_140FCFFE0 tFirst;
    Argument_140FCFFE0 tSecond;
    tFirst.nFormat = 0x19;
    tSecond.nFormat = 0x21;
    tFirst.pData = pFirst->pData;
    tFirst.nFirst = pFirst->nFirst;
    tFirst.nSecond = pFirst->nSecond;
    tSecond.pData = pSecond->pData;
    tSecond.nFirst = pSecond->nFirst;
    tSecond.nSecond = pSecond->nSecond;
    sub_0000000140FCD1C0(pContext, 0, &tFirst, &tSecond);
}
