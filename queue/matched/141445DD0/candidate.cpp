struct Obj_141445DD0 { void* vtbl; unsigned long long nUsed; unsigned long long nCapacity; void* p18; unsigned long long nReserved; };

// 0x0000000141445DD0
bool sub_0000000141445DD0(const Obj_141445DD0* pThis, unsigned long long nSize)
{
    return nSize <= pThis->nCapacity - pThis->nReserved - pThis->nUsed;
}
