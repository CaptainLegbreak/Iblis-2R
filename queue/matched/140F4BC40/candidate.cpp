struct Descriptor_140F4BC40
{
    void* pData;
    int nFirst;
    int nSecond;

    Descriptor_140F4BC40() {}
};

struct Argument_140F4BC40
{
    void* pData;      // 0x00
    int nFirst;       // 0x08
    int nSecond;      // 0x0C
    int nFormat;      // 0x10

    Argument_140F4BC40() {}
};

void sub_0000000140F48A20(void* pContext, int nFlags, Argument_140F4BC40* pFirst, Argument_140F4BC40* pSecond);   // 0x0000000140F48A20

// Forwards the two descriptors to 0x140F48A20, tagged with formats 0x1F and 0x21.
// 0x0000000140F4BC40
void sub_0000000140F4BC40(const Descriptor_140F4BC40* pFirst, void* pContext, const Descriptor_140F4BC40* pSecond)
{
    Argument_140F4BC40 tFirst;
    Argument_140F4BC40 tSecond;
    tFirst.nFormat = 0x1F;
    tSecond.nFormat = 0x21;
    tFirst.pData = pFirst->pData;
    tFirst.nFirst = pFirst->nFirst;
    tFirst.nSecond = pFirst->nSecond;
    tSecond.pData = pSecond->pData;
    tSecond.nFirst = pSecond->nFirst;
    tSecond.nSecond = pSecond->nSecond;
    sub_0000000140F48A20(pContext, 0, &tFirst, &tSecond);
}
