// Sets flag 4 in the 32-bit flags at +0x18 and returns the object, so calls can chain.

struct sub_00000001414A1E00_Object
{
    char unk0x00[0x18];
    unsigned int dwFlags;           // +0x18
};

// 0x00000001414A1E00
sub_00000001414A1E00_Object* sub_00000001414A1E00(sub_00000001414A1E00_Object* pObject)
{
    pObject->dwFlags |= 4;
    return pObject;
}
