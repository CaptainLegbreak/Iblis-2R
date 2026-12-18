// ProcessGameLoadBVT.cpp: when the test's object (+8) is in state 2 (expansion), logs and converts it to the
// next state (0x1402D1990); otherwise asserts it is already in state 3.

#include "D2Assert.h"

struct sub_0000000140250AC0_Object
{
    unsigned char _unk0x000[0x124];
    unsigned char nState;                              // +0x124
};

struct sub_0000000140250AC0_Test
{
    void* pUnk00;
    void* pHandle;                                     // +0x08
    char _unk0x10[0x20];
    const char* szName;                                // +0x30
};

sub_0000000140250AC0_Object* sub_00000001402D3270(void* pHandle);   // 0x00000001402D3270
void sub_000000014123B050_Log(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x000000014123B050
void sub_00000001402D1990();   // 0x00000001402D1990

// 0x0000000140250AC0
void sub_0000000140250AC0(sub_0000000140250AC0_Test* pTest)
{
    sub_0000000140250AC0_Object* pObject = sub_00000001402D3270(pTest->pHandle);
    if (pObject)
    {
        if (pObject->nState == 2)
        {
#line 322 "D2Client\\src\\Game\\BVT\\ProcessGameLoadBVT.cpp"
            sub_000000014123B050_Log("Bvt", 2, __FILE__, __LINE__, "Converting from Expansion to Garden: %s", pTest->szName);
            sub_00000001402D1990();
        }
        else
        {
#line 327 "D2Client\\src\\Game\\BVT\\ProcessGameLoadBVT.cpp"
            D2_ASSERT(pObject->nState == 3);
        }
    }
}
