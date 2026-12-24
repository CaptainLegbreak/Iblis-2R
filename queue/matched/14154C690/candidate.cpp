struct IAllocator_14154C690
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14154C690* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs allocator interface named per unit
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
struct Span_14154C690
{
    void* pData;
    void* pEnd;
};
struct Buffer_14154C690
{
    Span_14154C690 span;
    long long nState;
};
extern Buffer_14154C690 g_0000000141DCE1E8;   // 0x0000000141DCE1E8

// 0x000000014154C690
void sub_000000014154C690()
{
    if ((int)g_0000000141DCE1E8.nState == 3 && g_0000000141DCE1E8.span.pData)
        sub_0000000140B3AC60()->Free(g_0000000141DCE1E8.span.pData);
    memset(&g_0000000141DCE1E8, 0, sizeof(g_0000000141DCE1E8));
}
