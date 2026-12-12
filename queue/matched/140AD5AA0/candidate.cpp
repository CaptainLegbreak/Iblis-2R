extern const void* const g_0000000141772408[];   // 0x0000000141772408
void sub_0000000140AD5E60(void* pObject, int nValue);   // 0x0000000140AD5E60

struct Object_0000000140AD5AA0
{
    const void* const* pVtable;
    char pad8[0x28 - 8];
    char* pBuffer;
    char aInline[0xD0 - 0x30];
    void* pExtra;
};

// 0x0000000140AD5AA0
Object_0000000140AD5AA0* sub_0000000140AD5AA0(Object_0000000140AD5AA0* pObject)
{
    pObject->pVtable = g_0000000141772408;
    pObject->pExtra = nullptr;
    pObject->pBuffer = pObject->aInline;
    sub_0000000140AD5E60(pObject, 0);
    return pObject;
}
