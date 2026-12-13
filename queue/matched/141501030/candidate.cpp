// Accessor shape read from the disassembly.

struct sub_0000000141501030_Object
{
    char unk0x00[0x8];
    unsigned int nSecond;                   // +0x08
    char unk0x0C[0xC];
    unsigned int nFirst;                   // +0x18
};

// 0x0000000141501030
bool sub_0000000141501030(sub_0000000141501030_Object* pObject)
{
    return pObject->nFirst >= pObject->nSecond;
}
