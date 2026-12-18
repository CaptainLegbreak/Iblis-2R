// True when 0x141A651D0 of the value and the field's id (+0x00) has any of the field's mask bits (+0x04).

struct sub_00000001411130E0_Field
{
    unsigned int nId;                                // +0x00
    unsigned int nMask;                              // +0x04
};

unsigned int sub_0000000141A651D0(unsigned int nValue, unsigned int nId);   // 0x0000000141A651D0

// 0x00000001411130E0
bool sub_00000001411130E0(sub_00000001411130E0_Field* pField, unsigned int nValue)
{
    return (sub_0000000141A651D0(nValue, pField->nId) & pField->nMask) != 0;
}
