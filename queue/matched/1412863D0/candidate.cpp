// Accessor shape read from the disassembly.

struct sub_00000001412863D0_Object
{
    char unk0x00[0x1E0];
    bool field;    // +0x1E0
};

// 0x00000001412863D0
bool sub_00000001412863D0(sub_00000001412863D0_Object* pObject)
{
    return pObject->field;
}
