// Returns the byte at +0x109 of the object it is given.

struct sub_00000001413BDE10_Object
{
    char _unk0x000[0x109];
    unsigned char nField109;                         // +0x109
};

// 0x00000001413BDE10
unsigned char sub_00000001413BDE10(const sub_00000001413BDE10_Object* pObject)
{
    return pObject->nField109;
}
