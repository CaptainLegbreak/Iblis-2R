struct Allocator_140CCA7C0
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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x140BB4BD0
void Release(void* pMember);   // 0x140663DD0
// iblis: differs the verified tree declares four pointer arguments; this call passes only the member pointer
struct Widget_14066E3D0;
void sub_000000014066E3D0(Widget_14066E3D0* pThis);   // 0x14066E3D0
// iblis: differs the verified tree declares this as ~Widget_14066E3D0; the call is the same destructor
void sub_000000014005F410(void*, size_t);   // 0x14005F410
// iblis: differs the verified tree declares this as a no-argument ret stub; this call passes the object and size as the original does
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Object_140CCA7C0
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

// 0x0000000140CCA7C0
Object_140CCA7C0* sub_0000000140CCA7C0(Object_140CCA7C0* pThis, unsigned int nFlags)
{
    auto allocator = reinterpret_cast<Allocator_140CCA7C0*>((char*)&g_0000000141A87F18);
    Release(pThis->member1F0);
    if (pThis->nCapacity3 >= 0)
    {
        void* pData = pThis->pData3;
        sub_0000000140BB4BD0()->Free(pData);
    }
    if (pThis->nCapacity2 >= 0)
    {
        void* pData = pThis->pData2;
        sub_0000000140BB4BD0()->Free(pData);
    }
    if (pThis->nCapacity1 >= 0)
    {
        void* pData = pThis->pData1;
        sub_0000000140BB4BD0()->Free(pData);
    }
    sub_000000014066E3D0(reinterpret_cast<Widget_14066E3D0*>(pThis));
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            allocator->Free(pThis);
        else
            sub_000000014005F410(pThis, sizeof(*pThis));
    }
    return pThis;
}
