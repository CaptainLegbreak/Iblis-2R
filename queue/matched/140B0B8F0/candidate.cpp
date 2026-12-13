void* sub_0000000140AD31D0(void** ppOut, void* pKey, void* pObject, void* pArg);   // 0x0000000140AD31D0
void* sub_0000000141434FA0(void* pOut, void* pKey);   // 0x0000000141434FA0
struct sub_0000000140B0B8F0_Object { char pad[0x48]; unsigned char nFlags; char pad2[0xF]; char aKey[0x10]; };

// 0x0000000140B0B8F0
void* sub_0000000140B0B8F0(sub_0000000140B0B8F0_Object* pObject, void** ppOut, int* pArg)
{
    if (*pArg > 0)
        return ppOut;
    if (pObject->nFlags & 1)
        return sub_0000000141434FA0(*ppOut, pObject->aKey);
    return sub_0000000140AD31D0(ppOut, pObject->aKey, pObject, pArg);
}
