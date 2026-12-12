// Accessor shape read from the disassembly.

struct sub_0000000141332F90_Inner
{
    void* field;    // +0x0
};

struct sub_0000000141332F90_Object
{
    char unk0x00[0x40];
    sub_0000000141332F90_Inner* pInner;    // +0x40
};

// 0x0000000141332F90
void* sub_0000000141332F90(sub_0000000141332F90_Object* pObject)
{
    return pObject->pInner->field;
}
