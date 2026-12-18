// Reads a signed bit field: 0x141A651D0 of the value and the field's id (+0x00), masked by +0x04 and shifted down
// by +0x08.

struct sub_00000001411136A0_Field
{
    unsigned int nId;                                // +0x00
    int nMask;                                       // +0x04
    int nShift;                                      // +0x08
};

int sub_0000000141A651D0(unsigned int nValue, unsigned int nId);   // 0x0000000141A651D0

// 0x00000001411136A0
int sub_00000001411136A0(sub_00000001411136A0_Field* pField, unsigned int nValue)
{
    return (sub_0000000141A651D0(nValue, pField->nId) & pField->nMask) >> pField->nShift;
}
