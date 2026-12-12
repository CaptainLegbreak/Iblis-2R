// Accessor shape read from the disassembly.

struct sub_000000014150EED0_Object
{
    char unk0x00[0x28];
    long long field;    // +0x28
};

// 0x000000014150EED0
bool sub_000000014150EED0(sub_000000014150EED0_Object* pObject)
{
    return pObject->field == 0;
}
