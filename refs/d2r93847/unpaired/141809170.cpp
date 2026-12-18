// Constructor: the base 0x1418F6E40, then a cleared count at +0xD0 and the current time (0x14122C2C0) at +0xD8.
// Written from the disassembly as a plain function.

struct sub_0000000141809170_Object
{
    char _unk0x00[0xD0];
    int nCount;                                      // +0xD0
    char _unk0xD4[0x4];
    unsigned long long nTime;                        // +0xD8
};

void sub_00000001418F6E40(sub_0000000141809170_Object* pObject);   // 0x00000001418F6E40
unsigned long long sub_000000014122C2C0();   // 0x000000014122C2C0

// 0x0000000141809170
sub_0000000141809170_Object* sub_0000000141809170(sub_0000000141809170_Object* pObject)
{
    sub_00000001418F6E40(pObject);
    pObject->nCount = 0;
    pObject->nTime = sub_000000014122C2C0();
    return pObject;
}
