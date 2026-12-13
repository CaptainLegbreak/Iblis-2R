struct Owner_140F7C930
{
    char _pad000[0x12C];
    bool bActive;               // 0x12C
    char _pad12D[0x144 - 0x12D];
    int nSourceValue;           // 0x144
    char _pad148[0x174 - 0x148];
    int nCopiedValue;           // 0x174
};

void sub_0000000140F7C4C0(Owner_140F7C930* pOwner);   // 0x0000000140F7C4C0
void sub_0000000140F7C750(Owner_140F7C930* pOwner);   // 0x0000000140F7C750

// 0x0000000140F7C930
bool sub_0000000140F7C930(Owner_140F7C930* pOwner)
{
    pOwner->nCopiedValue = pOwner->nSourceValue;
    sub_0000000140F7C4C0(pOwner);
    sub_0000000140F7C750(pOwner);
    pOwner->bActive = true;
    return true;
}
