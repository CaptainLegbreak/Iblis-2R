struct Allocator_140C4F8D0
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void Free(void*) = 0;
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x140B3AC60
void Release(void* pMember);   // 0x1405F4490
// iblis: differs the verified tree declares four pointer arguments; this call passes only the member pointer
struct Widget_1405FEA90;
void sub_00000001405FEA90(Widget_1405FEA90* pThis);   // 0x1405FEA90
// iblis: differs the verified tree declares this as ~Widget_1405FEA90; the call is the same destructor
void sub_0000000140063C80(void*, size_t);   // 0x140063C80
// iblis: differs the verified tree declares this as a no-argument ret stub; this call passes the object and size as the original does
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Object_140C4F8D0
{
    char pad000[0x168];             // 0x00
    void* volatile pData1;          // 0x168
    char pad170[0x08];
    long long nCapacity1;           // 0x178
    char pad180[0x10];
    void* volatile pData2;          // 0x190
    char pad198[0x08];
    long long nCapacity2;           // 0x1A0
    char pad1A8[0x10];
    void* volatile pData3;          // 0x1B8
    char pad1C0[0x08];
    long long nCapacity3;           // 0x1C8
    char pad1D0[0x20];
    char member1F0[0x10];           // 0x1F0
};
// iblis: differs This caller supplies the object and allocation size.

// 0x0000000140C4F8D0
Object_140C4F8D0* sub_0000000140C4F8D0(Object_140C4F8D0* pThis, unsigned int nFlags)
{
    auto allocator = reinterpret_cast<Allocator_140C4F8D0*>((char*)&g_0000000141998D18);
    Release(pThis->member1F0);
    if (pThis->nCapacity3 >= 0)
    {
        void* pData = pThis->pData3;
        sub_0000000140B3AC60()->Free(pData);
    }
    if (pThis->nCapacity2 >= 0)
    {
        void* pData = pThis->pData2;
        sub_0000000140B3AC60()->Free(pData);
    }
    if (pThis->nCapacity1 >= 0)
    {
        void* pData = pThis->pData1;
        sub_0000000140B3AC60()->Free(pData);
    }
    sub_00000001405FEA90(reinterpret_cast<Widget_1405FEA90*>(pThis));
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            allocator->Free(pThis);
        else
            sub_0000000140063C80(pThis, sizeof(*pThis));
    }
    return pThis;
}
