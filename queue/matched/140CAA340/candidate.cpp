struct Allocator_140CAA340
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
struct Object_0000000140CAA430;
void sub_0000000140CAA430(Object_0000000140CAA430* pThis);   // 0x140CAA430
struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x140085E30
void Release(void* pMember);   // 0x140663DD0
// iblis: differs the verified tree declares four pointer arguments; this call passes only the member pointer
struct Widget_14066E3D0;
void sub_000000014066E3D0(Widget_14066E3D0* pThis);   // 0x14066E3D0
// iblis: differs the verified tree declares this as ~Widget_14066E3D0; the call is the same destructor
void sub_000000014005F410(void*, size_t);   // 0x14005F410
// iblis: differs the verified tree declares this as a no-argument ret stub; this call passes the object and size as the original does
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Object_140CAA340
{
    char pad000[0x198];             // 0x00
    char member198[0x28];           // 0x198
    void* volatile pData1;          // 0x1C0
    char pad1C8[0x08];
    long long nCapacity1;           // 0x1D0
    char pad1D8[0x18];
    void* volatile pData2;          // 0x1F0
    char pad1F8[0x08];
    long long nCapacity2;           // 0x200
    char pad208[0x60];
    char member268[0x20];           // 0x268
    char member288[0x28];           // 0x288
    char member2B0[0x50];           // 0x2B0
};
// iblis: differs This caller supplies the object and allocation size.

// 0x0000000140CAA340
Object_140CAA340* sub_0000000140CAA340(Object_140CAA340* pThis, unsigned int nFlags)
{
    auto allocator = reinterpret_cast<Allocator_140CAA340*>((char*)&g_0000000141A87F18);
    sub_0000000140CAA430(reinterpret_cast<Object_0000000140CAA430*>(pThis->member2B0));
    Member_140079D20(reinterpret_cast<D2BucketTable*>(pThis->member288));
    Member_140079D20(reinterpret_cast<D2BucketTable*>(pThis->member268));
    if (pThis->nCapacity2 >= 0)
    {
        void* pData = pThis->pData2;
        sub_0000000140BB4BD0()->Free(pData);
        pThis->pData2 = nullptr;
    }
    if (pThis->nCapacity1 >= 0)
    {
        void* pData = pThis->pData1;
        sub_0000000140BB4BD0()->Free(pData);
    }
    Release(pThis->member198);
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
