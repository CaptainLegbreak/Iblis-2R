// Accessor shape read from the disassembly.

struct sub_0000000140DE8D20_Object
{
    char unk0x00[0x230];
    void* field;    // +0x230
};

// 0x0000000140DE8D20
int sub_0000000140DE8D20(sub_0000000140DE8D20_Object* pObject, void* nValue)
{
    pObject->field = nValue;
    return 0;
}
