// Constructor: runs the base 0x1418F6E40, stores the value at +0xD0 and the current tick (0x14122C2C0) at +0xD8.
// Written from the disassembly.

struct sub_0000000141809170_Object;

struct sub_00000001418091A0_Object
{
    char _unk0x00[0xD0];
    int nD0;                                         // +0xD0
    unsigned long long nD8;                          // +0xD8
};

void sub_00000001418F6E40(sub_0000000141809170_Object* pObject);   // 0x00000001418F6E40
unsigned long long sub_000000014122C2C0();   // 0x000000014122C2C0

// 0x00000001418091A0
sub_00000001418091A0_Object* sub_00000001418091A0(sub_00000001418091A0_Object* pObject, void* pUnused, int nValue)
{
    sub_00000001418F6E40(reinterpret_cast<sub_0000000141809170_Object*>(pObject));
    pObject->nD0 = nValue;
    pObject->nD8 = sub_000000014122C2C0();
    return pObject;
}
