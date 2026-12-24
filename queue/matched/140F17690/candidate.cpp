struct Owner_140F17690
{
    char _pad000[0x12C];
    bool bActive;               // 0x12C
};

void sub_0000000140F16600(Owner_140F17690* pOwner, bool bFlag);   // 0x0000000140F16600
bool sub_0000000140F16B80(void* pThis, bool bFlag);   // 0x0000000140F16B80
void sub_0000000140F176D0(Owner_140F17690* pOwner);               // 0x0000000140F176D0

// 0x0000000140F17690
bool sub_0000000140F17690(Owner_140F17690* pOwner)
{
    sub_0000000140F16600(pOwner, false);
    sub_0000000140F16B80((void*)pOwner, true);
    sub_0000000140F176D0(pOwner);
    pOwner->bActive = true;
    return true;
}
