struct Descriptor_140FD0430
{
    void* pData;
    int nFirst;
    int nSecond;

    Descriptor_140FD0430() {}
};

struct Argument_140FD0430
{
    void* pData;      // 0x00
    int nFirst;       // 0x08
    int nSecond;      // 0x0C
    int nFormat;      // 0x10

    Argument_140FD0430() {}
};

void sub_0000000140FCB070(void* pContext, int nFlags, Argument_140FD0430* pFirst, Argument_140FD0430* pSecond);   // 0x0000000140FCB070

// Forwards the two descriptors to 0x140FCB070, tagged with formats 0x1B and 0x20.
// 0x0000000140FD0430
void sub_0000000140FD0430(const Descriptor_140FD0430* pFirst, void* pContext, const Descriptor_140FD0430* pSecond)
{
    Argument_140FD0430 tFirst;
    Argument_140FD0430 tSecond;
    tFirst.nFormat = 0x1B;
    tSecond.nFormat = 0x20;
    tFirst.pData = pFirst->pData;
    tFirst.nFirst = pFirst->nFirst;
    tFirst.nSecond = pFirst->nSecond;
    tSecond.pData = pSecond->pData;
    tSecond.nFirst = pSecond->nFirst;
    tSecond.nSecond = pSecond->nSecond;
    sub_0000000140FCB070(pContext, 0, &tFirst, &tSecond);
}
