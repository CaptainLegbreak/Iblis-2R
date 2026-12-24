struct IAllocator_14154C3E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14154C3E0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs allocator interface named per unit
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
struct Span_14154C3E0
{
    void* pData;
    void* pEnd;
};
struct Buffer_14154C3E0
{
    Span_14154C3E0 span;
    long long nState;
};
extern Buffer_14154C3E0 g_0000000141DCE188;   // 0x0000000141DCE188

// 0x000000014154C3E0
void sub_000000014154C3E0()
{
    if ((int)g_0000000141DCE188.nState == 3 && g_0000000141DCE188.span.pData)
        sub_0000000140B3AC60()->Free(g_0000000141DCE188.span.pData);
    memset(&g_0000000141DCE188, 0, sizeof(g_0000000141DCE188));
}
