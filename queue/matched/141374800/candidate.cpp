// Accessor shape read from the disassembly.

struct sub_0000000141374800_Object
{
    char unk0x00[0xD8];
    int field;    // +0xD8
};

// 0x0000000141374800
bool sub_0000000141374800(sub_0000000141374800_Object* pObject, int nValue)
{
    pObject->field = nValue;
    return true;
}
