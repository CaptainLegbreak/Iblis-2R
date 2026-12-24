// Accessor shape read from the disassembly.

struct sub_0000000140AAF770_Object
{
    char unk0x00[0x140];
    bool field;    // +0x140
};

// 0x0000000140AAF770
bool sub_0000000140AAF770(sub_0000000140AAF770_Object* pObject)
{
    return pObject->field;
}
