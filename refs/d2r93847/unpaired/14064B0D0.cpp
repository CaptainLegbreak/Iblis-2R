// Builds two {object, value} pairs on the stack from the argument and hands them to 0x14063E2A0. Written from the
// disassembly.

struct sub_000000014064B0D0_Source
{
    void* p00;                                       // +0x00
    void* p08;                                       // +0x08
};

struct sub_000000014064B0D0_Pair
{
    void* pObject;                                   // +0x00
    void* pValue;                                    // +0x08
};

void sub_000000014063E2A0(sub_000000014064B0D0_Pair* pFirst, sub_000000014064B0D0_Pair* pSecond);   // 0x000000014063E2A0

// 0x000000014064B0D0
void sub_000000014064B0D0(sub_000000014064B0D0_Source* pSource)
{
    sub_000000014064B0D0_Pair tSecond;
    sub_000000014064B0D0_Pair tFirst;
    tSecond.pValue = pSource->p00;
    tSecond.pObject = pSource;
    tFirst.pObject = pSource;
    tFirst.pValue = pSource->p08;
    sub_000000014063E2A0(&tFirst, &tSecond);
}
