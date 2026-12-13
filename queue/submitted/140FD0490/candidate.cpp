struct Descriptor_140FD0500
{
    void* pData;
    int nFirst;
    int nSecond;

    Descriptor_140FD0500() {}
};

struct Argument_140FD0500
{
    void* pData;      // 0x00
    int nFirst;       // 0x08
    int nSecond;      // 0x0C
    int nFormat;      // 0x10

    Argument_140FD0500() {}
};

void sub_0000000140FCB590(void* pContext, long long nFlags, Argument_140FD0500* pFirst, Argument_140FD0500* pSecond);   // 0x0000000140FCB590
// iblis: differs this caller passes the flags in a full 64-bit register (mov rdx, r11), so the parameter is 64-bit; callers that pass 0 cannot show it

// Forwards the two descriptors to 0x140fcb590 with the caller's flags, tagged with formats 0x22 and 0x21.
// 0x0000000140FD0490
void sub_0000000140FD0490(const Descriptor_140FD0500* pFirst, void* pContext, const Descriptor_140FD0500* pSecond, long long nFlags)
{
    Argument_140FD0500 tFirst;
    Argument_140FD0500 tSecond;
    tFirst.nFormat = 0x22;
    tSecond.nFormat = 0x21;
    tFirst.pData = pFirst->pData;
    tFirst.nFirst = pFirst->nFirst;
    tFirst.nSecond = pFirst->nSecond;
    tSecond.pData = pSecond->pData;
    tSecond.nFirst = pSecond->nFirst;
    tSecond.nSecond = pSecond->nSecond;
    sub_0000000140FCB590(pContext, nFlags, &tFirst, &tSecond);
}
