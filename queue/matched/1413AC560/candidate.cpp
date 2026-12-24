// Accessor shape read from the disassembly.

struct sub_00000001413AC560_Object
{
    char unk0x00[0x38];
    int field;    // +0x38
};

// 0x00000001413AC560
void sub_00000001413AC560(sub_00000001413AC560_Object* pObject)
{
    pObject->field = 2;
}
