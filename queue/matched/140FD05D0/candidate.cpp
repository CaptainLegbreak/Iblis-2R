struct Descriptor_140FD05D0
{
    void* pData;
    int nFirst;
    int nSecond;

    Descriptor_140FD05D0() {}
};

struct Argument_140FD0500
{
    void* pData;      // 0x00
    int nFirst;       // 0x08
    int nSecond;      // 0x0C
    int nFormat;      // 0x10

    Argument_140FD0500() {}
};

void sub_0000000140FCB590(void* pContext, int nFlags, Argument_140FD0500* pFirst, Argument_140FD0500* pSecond);   // 0x0000000140FCB590

// Forwards the two descriptors to 0x140FCB590, tagged with formats 0x1B and 0x21.
// 0x0000000140FD05D0
void sub_0000000140FD05D0(const Descriptor_140FD05D0* pFirst, void* pContext, const Descriptor_140FD05D0* pSecond)
{
    Argument_140FD0500 tFirst;
    Argument_140FD0500 tSecond;
    tFirst.nFormat = 0x1B;
    tSecond.nFormat = 0x21;
    tFirst.pData = pFirst->pData;
    tFirst.nFirst = pFirst->nFirst;
    tFirst.nSecond = pFirst->nSecond;
    tSecond.pData = pSecond->pData;
    tSecond.nFirst = pSecond->nFirst;
    tSecond.nSecond = pSecond->nSecond;
    sub_0000000140FCB590(pContext, 0, &tFirst, &tSecond);
}
