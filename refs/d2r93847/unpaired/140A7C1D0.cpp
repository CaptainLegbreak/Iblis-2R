// Clears the flag at +0x150, runs 0x140A79520 on the members at +0x130 and +0x140, then 0x140A74360 on the object.
// Written from the disassembly.

struct sub_0000000140A7C1D0_Object
{
    char _unk0x000[0x130];
    unsigned char aMember130[0x10];                  // +0x130
    unsigned char aMember140[0x10];                  // +0x140
    bool b150;                                       // +0x150
};

void sub_0000000140A79520(void* pMember);   // 0x0000000140A79520
void sub_0000000140A74360(sub_0000000140A7C1D0_Object* pObject);   // 0x0000000140A74360

// 0x0000000140A7C1D0
void sub_0000000140A7C1D0(sub_0000000140A7C1D0_Object* pObject)
{
    pObject->b150 = false;
    sub_0000000140A79520(pObject->aMember130);
    sub_0000000140A79520(pObject->aMember140);
    sub_0000000140A74360(pObject);
}
