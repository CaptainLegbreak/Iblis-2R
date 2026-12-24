// Accessor shape read from the disassembly.

struct sub_0000000140D64A50_Object
{
    char unk0x00[0x230];
    void* field;    // +0x230
};

// 0x0000000140D64A50
int sub_0000000140D64A50(sub_0000000140D64A50_Object* pObject, void* nValue)
{
    pObject->field = nValue;
    return 0;
}
