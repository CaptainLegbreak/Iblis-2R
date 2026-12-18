// Runs 0x140A9AC60 and 0x140A9A610 on the object, hands the object to 0x140A98300 on its member at +0xB8, then runs
// 0x140A74100; always true. Written from the disassembly.

struct sub_0000000140A9A5D0_Object
{
    char _unk0x00[0xB8];
    unsigned char aMemberB8[0x8];                    // +0xB8
};

void sub_0000000140A9AC60(sub_0000000140A9A5D0_Object* pObject);   // 0x0000000140A9AC60
void sub_0000000140A9A610(sub_0000000140A9A5D0_Object* pObject);   // 0x0000000140A9A610
void sub_0000000140A98300(void* pMember, sub_0000000140A9A5D0_Object* pObject);   // 0x0000000140A98300
bool sub_0000000140A74100(void* pObject);   // 0x0000000140A74100

// 0x0000000140A9A5D0
bool sub_0000000140A9A5D0(sub_0000000140A9A5D0_Object* pObject)
{
    sub_0000000140A9AC60(pObject);
    sub_0000000140A9A610(pObject);
    sub_0000000140A98300(pObject->aMemberB8, pObject);
    sub_0000000140A74100(pObject);
    return true;
}
