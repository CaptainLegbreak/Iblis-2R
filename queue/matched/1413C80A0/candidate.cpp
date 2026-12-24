struct sub_00000001413C80A0_Base;
struct sub_00000001413C80A0_VTable { void* pSlots[3]; unsigned __int64 (*pfnGet)(sub_00000001413C80A0_Base* pThis); };
struct sub_00000001413C80A0_Base { sub_00000001413C80A0_VTable* pVTable; };

// 0x00000001413C80A0
unsigned __int64 sub_00000001413C80A0(char* pThis)
{
    int* pVbTable = *(int**)(pThis - 0xB0);
    pThis -= 0xB0;
    sub_00000001413C80A0_Base* pBase = (sub_00000001413C80A0_Base*)(pThis + pVbTable[1]);
    return pBase->pVTable->pfnGet(pBase) >> 1;
}
