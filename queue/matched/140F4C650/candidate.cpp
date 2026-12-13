void sub_0000000140F4A770(void* pPart);   // 0x0000000140F4A770
struct sub_0000000140F4C650_Object;
struct sub_0000000140F4C650_VTable { void* pSlots[6]; void (*pfnUpdate)(sub_0000000140F4C650_Object* pThis); };
struct sub_0000000140F4C650_Object { sub_0000000140F4C650_VTable* pVTable; char pad[0x338]; char aPart[8]; };

// 0x0000000140F4C650
void sub_0000000140F4C650(sub_0000000140F4C650_Object* pObject)
{
    sub_0000000140F4A770(pObject->aPart);
    pObject->pVTable->pfnUpdate(pObject);
}
