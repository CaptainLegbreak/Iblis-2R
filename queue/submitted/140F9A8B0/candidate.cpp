void sub_0000000140F9AEB0(void* pObject, bool bFlag);   // 0x0000000140F9AEB0
void sub_00000001407EC940(void* pObject);   // 0x00000001407EC940

// 0x0000000140F9A8B0
bool sub_0000000140F9A8B0(void* pObject)
{
    sub_0000000140F9AEB0(pObject, true);
    sub_00000001407EC940(pObject);
    return true;
}
