struct sub_00000001414566E0_Base;
struct sub_00000001414566E0_VTable { void* pSlots[3]; unsigned __int64 (*pfnGet)(sub_00000001414566E0_Base* pThis); };
struct sub_00000001414566E0_Base { sub_00000001414566E0_VTable* pVTable; };

// 0x00000001414566E0
unsigned __int64 sub_00000001414566E0(char* pThis)
{
    int* pVbTable = *(int**)(pThis - 0xB0);
    pThis -= 0xB0;
    sub_00000001414566E0_Base* pBase = (sub_00000001414566E0_Base*)(pThis + pVbTable[1]);
    return pBase->pVTable->pfnGet(pBase) >> 1;
}
