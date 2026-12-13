// Accessor shape read from the disassembly.

struct sub_00000001412C7F90_Object
{
    char unk0x00[0x140];
    int field;    // +0x140
};

// 0x00000001412C7F90
void sub_00000001412C7F90(sub_00000001412C7F90_Object* pObject)
{
    pObject->field = 3;
}
