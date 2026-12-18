// ProcessGameLoadBVT.cpp: asserts that the result 0x1405FF0B0 returns for the test's object (+8) has its flag
// (+0x10) clear.
#include "D2Assert.h"

struct sub_0000000140250920_Result
{
    char aUnk00[0x10];
    bool bFlag;                                        // +0x10
};

struct sub_0000000140250920_Test
{
    void* pUnk00;
    void* pTarget;                                     // +0x08
};

sub_0000000140250920_Result* sub_00000001405FF0B0(sub_0000000140250920_Result* pResult, void* pTarget);   // 0x00000001405FF0B0

// 0x0000000140250920
void sub_0000000140250920(sub_0000000140250920_Test* pTest)
{
    sub_0000000140250920_Result tResult;
#line 138 "D2Client\\src\\Game\\BVT\\ProcessGameLoadBVT.cpp"
    D2_ASSERT(!sub_00000001405FF0B0(&tResult, pTest->pTarget)->bFlag);
}
