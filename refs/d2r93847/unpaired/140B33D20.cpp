// When the flag at +0x150 is set, runs 0x140B33D90 with 0 first; then hands the argument to 0x140A7CAC0. Written
// from the disassembly.

struct sub_0000000140B33D20_Object
{
    char _unk0x000[0x150];
    bool b150;                                       // +0x150
};

void sub_0000000140B33D90(sub_0000000140B33D20_Object* pObject, int nValue);   // 0x0000000140B33D90
void sub_0000000140A7CAC0(sub_0000000140B33D20_Object* pObject, void* pArg);   // 0x0000000140A7CAC0

// 0x0000000140B33D20
void sub_0000000140B33D20(sub_0000000140B33D20_Object* pObject, void* pArg)
{
    if (pObject->b150)
    {
        sub_0000000140B33D90(pObject, 0);
    }

    sub_0000000140A7CAC0(pObject, pArg);
}
