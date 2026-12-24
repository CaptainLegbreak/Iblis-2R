struct Owner_98D5A0;
void sub_000000014091A9E0(Owner_98D5A0*owner);   // 0x000000014091A9E0

// 0x0000000140819EB0
void sub_0000000140819EB0(char* pThis)
{
    void* pData = *(void**)pThis;
    if (pData)
    {
        sub_000000014091A9E0((Owner_98D5A0*)pData);
    }
}
