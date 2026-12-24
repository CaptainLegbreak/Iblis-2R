struct DynArray;
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void sub_000000014005CC40(DynArray* pArray);   // 0x000000014005CC40

struct Object_00000001407D6ED0 { void* pData; void* pEnd; long long nCapacity; char pad18[0x10]; char aMember[8]; };

// 0x00000001407D6ED0
void sub_00000001407D6ED0(Object_00000001407D6ED0* pObject)
{
    sub_000000014005CC40(reinterpret_cast<DynArray*>(pObject->aMember));
    if (pObject->nCapacity >= 0)
    {
        void* pData = pObject->pData;
        sub_0000000140B3AC60()->Free(pData);
    }
}
