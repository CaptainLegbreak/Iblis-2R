struct D2AllocatorStrc
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100

struct Unit
{
    char unk0x00[0x38];
    void* pBuffer;                          // 0x38
};

struct sub_00000001402533C0_Obj;
void sub_00000001402533C0(sub_00000001402533C0_Obj* pObj);   // 0x00000001402533C0
void sub_000000014026DF10(Unit* pUnit);   // 0x000000014026DF10
struct Object_140227350;
void sub_000000014027E2A0(Object_140227350* pObject);   // 0x000000014027E2A0

// 0x0000000140227350
void sub_0000000140227350(Unit* pObject)
{
    if (!pObject)
        return;

    sub_00000001402533C0((sub_00000001402533C0_Obj*)pObject);
    void* pBuffer = pObject->pBuffer;
    if (pBuffer)
    {
        sub_00000001407D0100();
        ((D2AllocatorStrc*)((char*)&allocator))->Free(pBuffer);
    }
    sub_000000014026DF10(pObject);
    sub_000000014027E2A0((Object_140227350*)pObject);
}
