struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct sub_00000001401AC680_Pool { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Release(void* p); };
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct sub_00000001401AC680_Obj { char pad[0x10]; void* pHandle; char pad2[8]; void* pData; char pad3[8]; long long nCapacity; };

// 0x00000001401AC680
void sub_00000001401AC680(sub_00000001401AC680_Obj* pThis)
{
    if (pThis->nCapacity >= 0)
    {
        void* pData = pThis->pData;
        sub_0000000140B3AC60()->Free(pData);
    }
    if (pThis->pHandle)
        ((sub_00000001401AC680_Pool*)((char*)&g_0000000141998D18))->Release(pThis->pHandle);
}
