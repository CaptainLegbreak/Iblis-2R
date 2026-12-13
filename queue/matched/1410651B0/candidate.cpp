float sub_00000001410648E0(void* p1);   // 0x00000001410648E0

// 0x00000001410651B0
float sub_00000001410651B0(char* pThis)
{
    void* pObject = *(void**)(pThis + 0x70);
    if (pObject)
        return sub_00000001410648E0(pObject);
    return 0.0f;
}
