struct Obj_1413B7790 { void* vtbl; unsigned long long nUsed; unsigned long long nCapacity; void* p18; unsigned long long nReserved; };

// 0x00000001413B7790
bool sub_00000001413B7790(const Obj_1413B7790* pThis, unsigned long long nSize)
{
    return nSize <= pThis->nCapacity - pThis->nReserved - pThis->nUsed;
}
