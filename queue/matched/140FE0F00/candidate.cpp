float sub_0000000140FE0620(void* p1);   // 0x0000000140FE0620

// 0x0000000140FE0F00
float sub_0000000140FE0F00(char* pThis)
{
    void* pObject = *(void**)(pThis + 0x70);
    if (pObject)
        return sub_0000000140FE0620(pObject);
    return 0.0f;
}
