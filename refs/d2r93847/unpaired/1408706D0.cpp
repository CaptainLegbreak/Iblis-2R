// Passes the two ints at +0x7EC/+0x7E8 and two empty optionals to 0x1408704F0. Written from the disassembly.

struct sub_00000001408706D0_Optional
{
    int nValue;                                      // +0x00
    bool bHasValue;                                  // +0x04
};

void sub_00000001408704F0(void* pObject, int nSecond, int nFirst, sub_00000001408706D0_Optional* pFirst, sub_00000001408706D0_Optional* pSecond);   // 0x00000001408704F0

struct sub_00000001408706D0_Object
{
    char _unk0x000[0x7E8];
    int n7E8;                                        // +0x7E8
    int n7EC;                                        // +0x7EC
};

// 0x00000001408706D0
void sub_00000001408706D0(sub_00000001408706D0_Object* pObject)
{
    sub_00000001408706D0_Optional tFirst;
    sub_00000001408706D0_Optional tSecond;
    tFirst.bHasValue = false;
    tSecond.bHasValue = false;
    sub_00000001408704F0(pObject, pObject->n7EC, pObject->n7E8, &tSecond, &tFirst);
}
