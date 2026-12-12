// Sets flag 4 in the 32-bit flags at +0x18 and returns the object, so calls can chain.

struct sub_0000000141530440_Object
{
    char unk0x00[0x18];
    unsigned int dwFlags;           // +0x18
};

// 0x0000000141530440
sub_0000000141530440_Object* sub_0000000141530440(sub_0000000141530440_Object* pObject)
{
    pObject->dwFlags |= 4;
    return pObject;
}
