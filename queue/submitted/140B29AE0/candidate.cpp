struct sub_0000000140B29AE0_VTable
{
    void* pSlots[6];
    void* (*pfnGet)(void* pThis);
};
struct sub_0000000140B29AE0_Object
{
    sub_0000000140B29AE0_VTable* pVTable;
    char pad[0x138];
    void* pValue;
};

// 0x0000000140B29AE0
bool sub_0000000140B29AE0(sub_0000000140B29AE0_Object* pObject)
{
    pObject->pValue = pObject->pVTable->pfnGet(pObject);
    return true;
}
