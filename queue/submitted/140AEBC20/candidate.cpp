void* sub_0000000140AD31D0(void** ppOut, void* pKey, void* pObject, void* pArg);   // 0x0000000140AD31D0
void* sub_0000000141434FA0(void* pOut, void* pKey);   // 0x0000000141434FA0
struct sub_0000000140AEBC20_Object { char pad[0x10]; char aKey[0x40]; bool bFlag; };

// 0x0000000140AEBC20
void* sub_0000000140AEBC20(sub_0000000140AEBC20_Object* pObject, void** ppOut, void* pArg)
{
    if (pObject->bFlag)
        return sub_0000000140AD31D0(ppOut, pObject->aKey, pObject, pArg);
    return sub_0000000141434FA0(*ppOut, pObject->aKey);
}
