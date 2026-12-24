// Accessor shape read from the disassembly.

struct sub_00000001412AC390_Inner
{
    void* field;    // +0x0
};

struct sub_00000001412AC390_Object
{
    char unk0x00[0x48];
    sub_00000001412AC390_Inner* pInner;    // +0x48
};

// 0x00000001412AC390
void* sub_00000001412AC390(sub_00000001412AC390_Object* pObject)
{
    return pObject->pInner->field;
}
