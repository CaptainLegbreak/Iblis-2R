// Accessor shape read from the disassembly.

struct sub_00000001414DF120_Object
{
    char unk0x00[0x691];
    bool field;    // +0x691
};

// 0x00000001414DF120
bool sub_00000001414DF120(sub_00000001414DF120_Object* pObject)
{
    return pObject->field;
}
