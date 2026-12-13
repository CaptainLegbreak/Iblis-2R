struct IAllocator_1415DAEB0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_1415DAEB0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs allocator interface named per unit
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
struct Span_1415DAEB0
{
    void* pData;
    void* pEnd;
};
struct Buffer_1415DAEB0
{
    Span_1415DAEB0 span;
    long long nState;
};
extern Buffer_1415DAEB0 g_0000000141EBD5B8;   // 0x0000000141EBD5B8

// 0x00000001415DAEB0
void sub_00000001415DAEB0()
{
    if ((int)g_0000000141EBD5B8.nState == 3 && g_0000000141EBD5B8.span.pData)
        sub_0000000140BB4BD0()->Free(g_0000000141EBD5B8.span.pData);
    memset(&g_0000000141EBD5B8, 0, sizeof(g_0000000141EBD5B8));
}
