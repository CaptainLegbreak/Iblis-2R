// Accessor shape read from the disassembly.

struct sub_000000014143BD50_Inner
{
    char unk0x00[0x10];
    int field;    // +0x10
};

struct sub_000000014143BD50_Object
{
    char unk0x00[0x8];
    sub_000000014143BD50_Inner* pInner;    // +0x8
};

// 0x000000014143BD50
int sub_000000014143BD50(sub_000000014143BD50_Object* pObject)
{
    return pObject->pInner->field;
}
