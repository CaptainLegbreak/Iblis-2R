// Accessor shape read from the disassembly.

struct sub_0000000141332E60_Inner
{
    void* field;    // +0x0
};

struct sub_0000000141332E60_Object
{
    char unk0x00[0x48];
    sub_0000000141332E60_Inner* pInner;    // +0x48
};

// 0x0000000141332E60
void* sub_0000000141332E60(sub_0000000141332E60_Object* pObject)
{
    return pObject->pInner->field;
}
