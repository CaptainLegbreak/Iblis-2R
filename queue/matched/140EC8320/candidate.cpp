void sub_0000000140EC6440(void* pPart);   // 0x0000000140EC6440
struct sub_0000000140EC8320_Object;
struct sub_0000000140EC8320_VTable { void* pSlots[6]; void (*pfnUpdate)(sub_0000000140EC8320_Object* pThis); };
struct sub_0000000140EC8320_Object { sub_0000000140EC8320_VTable* pVTable; char pad[0x338]; char aPart[8]; };

// 0x0000000140EC8320
void sub_0000000140EC8320(sub_0000000140EC8320_Object* pObject)
{
    sub_0000000140EC6440(pObject->aPart);
    pObject->pVTable->pfnUpdate(pObject);
}
