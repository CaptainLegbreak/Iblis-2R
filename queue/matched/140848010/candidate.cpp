struct Array_14005CC30;
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_000000014005CC30(Array_14005CC30* pArray);   // 0x000000014005CC30

struct Object_0000000140848010 { void* pData; void* pEnd; long long nCapacity; char pad18[0x10]; char aMember[8]; };

// 0x0000000140848010
void sub_0000000140848010(Object_0000000140848010* pObject)
{
    sub_000000014005CC30(reinterpret_cast<Array_14005CC30*>(pObject->aMember));
    if (pObject->nCapacity >= 0)
    {
        void* pData = pObject->pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
}
