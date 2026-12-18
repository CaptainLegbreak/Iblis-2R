// Reads the current value (0x141818030), applies it through 0x141817BD0(1, value) and keeps it at +0x2C unless that
// reports 1000. Written from the disassembly.

struct sub_00000001418188B0_Object
{
    char _unk0x00[0x2C];
    int n2C;                                         // +0x2C
};

int sub_0000000141818030();   // 0x0000000141818030
int sub_0000000141817BD0(int nKind, int nValue);   // 0x0000000141817BD0

// 0x00000001418188B0
void sub_00000001418188B0(sub_00000001418188B0_Object* pObject)
{
    const int nValue = sub_0000000141818030();
    if (sub_0000000141817BD0(1, nValue) != 1000)
    {
        pObject->n2C = nValue;
    }
}
