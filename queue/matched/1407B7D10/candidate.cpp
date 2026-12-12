// 0x00000001407B7D10
void sub_00000001407B7D10(char* pThis, void** ppValue)
{
    if (*(void**)pThis == *ppValue)
    {
        *(bool*)(pThis + 8) = true;
    }
}
