// 0x000000014026DAC0
bool sub_000000014026DAC0(char* pThis, void** ppValue)
{
    **(void***)(pThis + 8) = *ppValue;
    return false;
}
