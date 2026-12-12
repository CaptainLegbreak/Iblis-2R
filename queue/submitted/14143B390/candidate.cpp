// Accessor shape read from the disassembly.

struct sub_000000014143B390_Object
{
    char unk0x00[0x38];
    int field;    // +0x38
};

// 0x000000014143B390
void sub_000000014143B390(sub_000000014143B390_Object* pObject)
{
    pObject->field = 2;
}
