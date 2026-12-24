void* sub_0000000140A59440(void** ppOut, void* pKey, void* pObject, void* pArg);   // 0x0000000140A59440
void* sub_00000001413A6170(void* pOut, void* pKey);   // 0x00000001413A6170
struct sub_0000000140A91B60_Object { char pad[0x48]; unsigned char nFlags; char pad2[0xF]; char aKey[0x10]; };

// 0x0000000140A91B60
void* sub_0000000140A91B60(sub_0000000140A91B60_Object* pObject, void** ppOut, int* pArg)
{
    if (*pArg > 0)
        return ppOut;
    if (pObject->nFlags & 1)
        return sub_00000001413A6170(*ppOut, pObject->aKey);
    return sub_0000000140A59440(ppOut, pObject->aKey, pObject, pArg);
}
