// 0x0000000140226B80
bool sub_0000000140226B80(char* pThis, void** ppValue)
{
    **(void***)(pThis + 8) = *ppValue;
    return false;
}
