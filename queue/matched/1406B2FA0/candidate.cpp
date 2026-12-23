struct Owner_67FF80;
void sub_000000014067FF80(Owner_67FF80* owner);   // 0x000000014067FF80

// 0x00000001406B2FA0
void sub_00000001406B2FA0(char* pThis)
{
    void* pObject = *(void**)(pThis + 0x598);
    if (pObject)
        sub_000000014067FF80((Owner_67FF80*)pObject);
}
