struct Owner_98D5A0;
void sub_000000014098D5A0(Owner_98D5A0*owner);   // 0x000000014098D5A0

// 0x000000014088B2B0
void sub_000000014088B2B0(char* pThis)
{
    void* pData = *(void**)pThis;
    if (pData)
    {
        sub_000000014098D5A0((Owner_98D5A0*)pData);
    }
}
