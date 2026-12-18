// Copies +0x17C to +0x1AC, then runs 0x140AFB280, 0x140AFAA40(true) and 0x140A7A0C0. Written from the disassembly.

struct sub_0000000140AF83B0_Object
{
    char _unk0x000[0x17C];
    int n17C;                                        // +0x17C
    char _unk0x180[0x2C];
    int n1AC;                                        // +0x1AC
};

void sub_0000000140AFB280(sub_0000000140AF83B0_Object* pObject);   // 0x0000000140AFB280
void sub_0000000140AFAA40(sub_0000000140AF83B0_Object* pObject, bool bFlag);   // 0x0000000140AFAA40
void sub_0000000140A7A0C0(void* pObject);   // 0x0000000140A7A0C0

// 0x0000000140AF83B0
void sub_0000000140AF83B0(sub_0000000140AF83B0_Object* pObject)
{
    pObject->n1AC = pObject->n17C;
    sub_0000000140AFB280(pObject);
    sub_0000000140AFAA40(pObject, true);
    sub_0000000140A7A0C0(pObject);
}
