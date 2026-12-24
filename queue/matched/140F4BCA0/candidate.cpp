struct Descriptor_140F4BD10
{
    void* pData;
    int nFirst;
    int nSecond;

    Descriptor_140F4BD10() {}
};

struct Argument_140F4BD10
{
    void* pData;      // 0x00
    int nFirst;       // 0x08
    int nSecond;      // 0x0C
    int nFormat;      // 0x10

    Argument_140F4BD10() {}
};

void sub_0000000140F48EF0(void* pContext, long long nFlags, Argument_140F4BD10* pFirst, Argument_140F4BD10* pSecond);   // 0x0000000140F48EF0
// iblis: differs this caller passes the flags in a full 64-bit register (mov rdx, r11), so the parameter is 64-bit; callers that pass 0 cannot show it

// Forwards the two descriptors to 0x140f48ef0 with the caller's flags, tagged with formats 0x19 and 0x21.
// 0x0000000140F4BCA0
void sub_0000000140F4BCA0(const Descriptor_140F4BD10* pFirst, void* pContext, const Descriptor_140F4BD10* pSecond, long long nFlags)
{
    Argument_140F4BD10 tFirst;
    Argument_140F4BD10 tSecond;
    tFirst.nFormat = 0x19;
    tSecond.nFormat = 0x21;
    tFirst.pData = pFirst->pData;
    tFirst.nFirst = pFirst->nFirst;
    tFirst.nSecond = pFirst->nSecond;
    tSecond.pData = pSecond->pData;
    tSecond.nFirst = pSecond->nFirst;
    tSecond.nSecond = pSecond->nSecond;
    sub_0000000140F48EF0(pContext, nFlags, &tFirst, &tSecond);
}
