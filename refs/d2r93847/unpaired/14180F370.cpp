void* sub_00000001400A4420(void* pObject);   // 0x00000001400A4420
void sub_00000001400A9E70(void* pWriter, const char* szText, int nLength);   // 0x00000001400A9E70

// 0x000000014180F370
void sub_000000014180F370(void** ppObject)
{
    void* pWriter = sub_00000001400A4420(*ppObject);
    sub_00000001400A9E70(pWriter, "\n", 1);
}
