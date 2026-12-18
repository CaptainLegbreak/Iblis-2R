// Runs 0x140C3CF80 on the member at +0x178 and returns true.

struct sub_0000000140B05190_Object
{
    char _unk0x00[0x178];
    char tMember;                                    // +0x178
};

struct sub_0000000140C3CF80_Object;
bool sub_0000000140C3CF80(sub_0000000140C3CF80_Object* pObject);   // 0x0000000140C3CF80

// 0x0000000140B05190
bool sub_0000000140B05190(sub_0000000140B05190_Object* pObject)
{
    sub_0000000140C3CF80(reinterpret_cast<sub_0000000140C3CF80_Object*>(&pObject->tMember));
    return true;
}
