// 0x0000000140748060
void sub_0000000140748060(char* pThis, void** ppValue)
{
    if (*(void**)pThis == *ppValue)
    {
        *(bool*)(pThis + 8) = true;
    }
}
