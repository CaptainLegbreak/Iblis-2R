bool sub_0000000140B75460(void* pObject);   // 0x0000000140B75460

// 0x0000000140AAA360
bool sub_0000000140AAA360(void* pUnused, void* pObject)
{
    return pObject && !sub_0000000140B75460(pObject);
}
