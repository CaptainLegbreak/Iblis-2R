struct IAllocator_1415DAC00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_1415DAC00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs allocator interface named per unit
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
struct Span_1415DAC00
{
    void* pData;
    void* pEnd;
};
struct Buffer_1415DAC00
{
    Span_1415DAC00 span;
    long long nState;
};
extern Buffer_1415DAC00 g_0000000141EBD558;   // 0x0000000141EBD558

// 0x00000001415DAC00
void sub_00000001415DAC00()
{
    if ((int)g_0000000141EBD558.nState == 3 && g_0000000141EBD558.span.pData)
        sub_0000000140BB4BD0()->Free(g_0000000141EBD558.span.pData);
    memset(&g_0000000141EBD558, 0, sizeof(g_0000000141EBD558));
}
