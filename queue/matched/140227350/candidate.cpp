struct D2AllocatorStrc
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

void sub_00000001407D0100();   // 0x00000001407D0100
extern char g_0000000141D0B100[];   // 0x0000000141D0B100

struct Object_140227350
{
    char unk0x00[0x38];
    void* pBuffer;                          // 0x38
};

void sub_00000001402533C0(Object_140227350* pObject);   // 0x00000001402533C0
void sub_000000014026DF10(Object_140227350* pObject);   // 0x000000014026DF10
void sub_000000014027E2A0(Object_140227350* pObject);   // 0x000000014027E2A0

// 0x0000000140227350
void sub_0000000140227350(Object_140227350* pObject)
{
    if (!pObject)
        return;

    sub_00000001402533C0(pObject);
    void* pBuffer = pObject->pBuffer;
    if (pBuffer)
    {
        sub_00000001407D0100();
        ((D2AllocatorStrc*)g_0000000141D0B100)->Free(pBuffer);
    }
    sub_000000014026DF10(pObject);
    sub_000000014027E2A0(pObject);
}
