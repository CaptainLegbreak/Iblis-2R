float sub_0000000140FE0610(void* p1);   // 0x0000000140FE0610

// 0x0000000140FE0EE0
float sub_0000000140FE0EE0(char* pThis)
{
    void* pObject = *(void**)(pThis + 0x70);
    if (pObject)
        return sub_0000000140FE0610(pObject);
    return 0.0f;
}
