void sub_000000014067FF80(void* p1);   // 0x000000014067FF80

// 0x00000001406B2FA0
void sub_00000001406B2FA0(char* pThis)
{
    void* pObject = *(void**)(pThis + 0x598);
    if (pObject)
        sub_000000014067FF80(pObject);
}
