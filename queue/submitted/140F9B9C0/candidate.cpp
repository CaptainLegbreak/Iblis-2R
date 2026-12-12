struct Owner_140F9B9C0
{
    char _pad000[0x12C];
    bool bActive;               // 0x12C
};

void sub_0000000140F9A930(Owner_140F9B9C0* pOwner, bool bFlag);   // 0x0000000140F9A930
void sub_0000000140F9AEB0(Owner_140F9B9C0* pOwner, bool bFlag);   // 0x0000000140F9AEB0
void sub_0000000140F9BA00(Owner_140F9B9C0* pOwner);               // 0x0000000140F9BA00

// 0x0000000140F9B9C0
bool sub_0000000140F9B9C0(Owner_140F9B9C0* pOwner)
{
    sub_0000000140F9A930(pOwner, false);
    sub_0000000140F9AEB0(pOwner, true);
    sub_0000000140F9BA00(pOwner);
    pOwner->bActive = true;
    return true;
}
