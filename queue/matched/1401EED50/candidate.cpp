struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct sub_00000001401EED50_Pool { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Release(void* p); };
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
// iblis: differs declared by value as the object whose slot 4 is called through its address
struct sub_00000001401EED50_Obj { char pad[0x10]; void* pHandle; char pad2[8]; void* pData; char pad3[8]; long long nCapacity; };

// 0x00000001401EED50
void sub_00000001401EED50(sub_00000001401EED50_Obj* pThis)
{
    if (pThis->nCapacity >= 0)
    {
        void* pData = pThis->pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
    if (pThis->pHandle)
        ((sub_00000001401EED50_Pool*)g_0000000141A87F18)->Release(pThis->pHandle);
}
