// True when any of the given bits is set in the flag byte at +0x122.

struct sub_0000000140635220_Object
{
    char _unk0x000[0x122];
    unsigned char nFlags;                            // +0x122
};

// 0x0000000140635220
bool sub_0000000140635220(const sub_0000000140635220_Object* pObject, unsigned char nMask)
{
    return (pObject->nFlags & nMask) != 0;
}
