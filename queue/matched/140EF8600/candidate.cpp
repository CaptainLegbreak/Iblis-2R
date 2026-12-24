struct Owner_140EF8600
{
    char _pad000[0x12C];
    bool bActive;               // 0x12C
    char _pad12D[0x144 - 0x12D];
    int nSourceValue;           // 0x144
    char _pad148[0x174 - 0x148];
    int nCopiedValue;           // 0x174
};

void sub_0000000140EF8190(Owner_140EF8600* pOwner);   // 0x0000000140EF8190
void sub_0000000140EF8420(Owner_140EF8600* pOwner);   // 0x0000000140EF8420

// 0x0000000140EF8600
bool sub_0000000140EF8600(Owner_140EF8600* pOwner)
{
    pOwner->nCopiedValue = pOwner->nSourceValue;
    sub_0000000140EF8190(pOwner);
    sub_0000000140EF8420(pOwner);
    pOwner->bActive = true;
    return true;
}
