// 0x00000001415C8D10  passes the derived object's field (+0x160) to 0x1415AE230 with 0 and 0x4000; returns 0
// D2R-only. The first argument is the base subobject at +0x38 of the derived class (cast down, null kept).

struct sub_00000001415C8D10_Base0
{
    char _unk0x00[0x38];
};

struct sub_00000001415C8D10_Base
{
    char _unk0x00[0x08];
};

struct sub_00000001415C8D10_Derived : sub_00000001415C8D10_Base0, sub_00000001415C8D10_Base
{
    char _unk0x40[0x160 - 0x40];
    int nValue160;                                     // +0x160
};

void sub_00000001415AE230(void* pTarget, int nArg, int nFlags, int nValue);   // 0x00000001415AE230

// 0x00000001415C8D10
int sub_00000001415C8D10(sub_00000001415C8D10_Base* pBase, void* pTarget)
{
    sub_00000001415AE230(pTarget, 0, 0x4000, static_cast<sub_00000001415C8D10_Derived*>(pBase)->nValue160);
    return 0;
}
