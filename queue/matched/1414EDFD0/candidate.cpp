// Stores a 64-bit value read through the second argument at +0x18.

struct sub_00000001414EDFD0_Object
{
    char unk0x00[0x18];
    void* pValue;                   // +0x18
};

// 0x00000001414EDFD0
void sub_00000001414EDFD0(sub_00000001414EDFD0_Object* pObject, void* const& pValue)
{
    pObject->pValue = pValue;
}
