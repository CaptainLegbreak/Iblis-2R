struct Descriptor_140F4C230
{
    void* pData;
    int nFirst;
    int nSecond;

    Descriptor_140F4C230() {}
};

struct Argument_140F4C230
{
    void* pData;      // 0x00
    int nFirst;       // 0x08
    int nSecond;      // 0x0C
    int nFormat;      // 0x10

    Argument_140F4C230() {}
};

void sub_0000000140F472C0(void* pContext, int nFlags, Argument_140F4C230* pFirst, Argument_140F4C230* pSecond);   // 0x0000000140F472C0

// Forwards the two descriptors to 0x140F472C0, tagged with formats 0x22 and 0x21.
// 0x0000000140F4C230
void sub_0000000140F4C230(const Descriptor_140F4C230* pFirst, void* pContext, const Descriptor_140F4C230* pSecond)
{
    Argument_140F4C230 tFirst;
    Argument_140F4C230 tSecond;
    tFirst.nFormat = 0x22;
    tSecond.nFormat = 0x21;
    tFirst.pData = pFirst->pData;
    tFirst.nFirst = pFirst->nFirst;
    tFirst.nSecond = pFirst->nSecond;
    tSecond.pData = pSecond->pData;
    tSecond.nFirst = pSecond->nFirst;
    tSecond.nSecond = pSecond->nSecond;
    sub_0000000140F472C0(pContext, 0, &tFirst, &tSecond);
}
