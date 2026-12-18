// ProcessGameLoadBVT: asserts that the object found for the test's handle (+8) is absent or in state 3.

struct sub_0000000140250A20_Object
{
    unsigned char _unk0x000[0x124];
    unsigned char nState;
};

struct sub_0000000140250A20_Test
{
    void* pUnk00;
    void* pHandle;
};

#include "D2Assert.h"

sub_0000000140250A20_Object* sub_00000001402D3270(void* pHandle);   // 0x00000001402D3270

// 0x0000000140250A20
void sub_0000000140250A20(sub_0000000140250A20_Test* pTest)
{
    sub_0000000140250A20_Object* pObject = sub_00000001402D3270(pTest->pHandle);
#line 351 "D2Client\\src\\Game\\BVT\\ProcessGameLoadBVT.cpp"
    D2_ASSERT(!pObject || pObject->nState == 3);
}
