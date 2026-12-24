void* sub_0000000140A59440(void** ppOut, void* pKey, void* pObject, void* pArg);   // 0x0000000140A59440
void* sub_00000001413A6170(void* pOut, void* pKey);   // 0x00000001413A6170
struct sub_0000000140A71E90_Object { char pad[0x10]; char aKey[0x40]; bool bFlag; };

// 0x0000000140A71E90
void* sub_0000000140A71E90(sub_0000000140A71E90_Object* pObject, void** ppOut, void* pArg)
{
    if (pObject->bFlag)
        return sub_0000000140A59440(ppOut, pObject->aKey, pObject, pArg);
    return sub_00000001413A6170(*ppOut, pObject->aKey);
}
