// Reads a bit field: 0x141A65AA0 of the id at +0x00, masked by +0x04 and shifted down by +0x08.

struct sub_00000001411136D0_Field
{
    unsigned int nId;                                // +0x00
    unsigned int nMask;                              // +0x04
    unsigned int nShift;                             // +0x08
};

unsigned int sub_0000000141A65AA0(unsigned int nId);   // 0x0000000141A65AA0

// 0x00000001411136D0
unsigned int sub_00000001411136D0(sub_00000001411136D0_Field* pField)
{
    return (sub_0000000141A65AA0(pField->nId) & pField->nMask) >> pField->nShift;
}
