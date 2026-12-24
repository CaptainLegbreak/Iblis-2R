// Accessor shape read from the disassembly.

struct sub_0000000141480890_Object
{
    char unk0x00[0x28];
    long long field;    // +0x28
};

// 0x0000000141480890
bool sub_0000000141480890(sub_0000000141480890_Object* pObject)
{
    return pObject->field == 0;
}
