void sub_0000000140F9A930(void* pObject, bool bFlag);   // 0x0000000140F9A930
void sub_00000001407EC940(void* pObject);   // 0x00000001407EC940

// 0x0000000140F9A8D0
bool sub_0000000140F9A8D0(void* pObject)
{
    sub_0000000140F9A930(pObject, true);
    sub_00000001407EC940(pObject);
    return true;
}
