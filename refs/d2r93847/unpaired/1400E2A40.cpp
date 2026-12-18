// Stores three bytes at +0x25, +0x26 and +0x27.

struct sub_00000001400E2A40_Object
{
    char _unk0x00[0x25];
    unsigned char nField25;                          // +0x25
    unsigned char nField26;                          // +0x26
    unsigned char nField27;                          // +0x27
};

// 0x00000001400E2A40
void sub_00000001400E2A40(sub_00000001400E2A40_Object* pObject, unsigned char nValue25, unsigned char nValue26, unsigned char nValue27)
{
    pObject->nField25 = nValue25;
    pObject->nField26 = nValue26;
    pObject->nField27 = nValue27;
}
