extern const void* const g_0000000141685200[];   // 0x0000000141685200
void sub_0000000140A5C0D0(void* pObject, int nValue);   // 0x0000000140A5C0D0

struct Object_0000000140A5BD10
{
    const void* const* pVtable;
    char pad8[0x28 - 8];
    char* pBuffer;
    char aInline[0xD0 - 0x30];
    void* pExtra;
};

// 0x0000000140A5BD10
Object_0000000140A5BD10* sub_0000000140A5BD10(Object_0000000140A5BD10* pObject)
{
    pObject->pVtable = g_0000000141685200;
    pObject->pExtra = nullptr;
    pObject->pBuffer = pObject->aInline;
    sub_0000000140A5C0D0(pObject, 0);
    return pObject;
}
