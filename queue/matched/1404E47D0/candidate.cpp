
struct Obj_1404E4080
{
    char aData[0xB8];
    Obj_1404E4080();   // 0x00000001404E4080
};

struct sub_0000000140190540_Obj
{
    const void* pVtbl;
    char pad8[0x198];
};
sub_0000000140190540_Obj* sub_0000000140190540(sub_0000000140190540_Obj* pThis, void* pFirst, void* pSecond);   // 0x0000000140190540
// iblis: differs the base constructor reads only this; the two arguments are passed on in registers

extern const char g_00000001417373B0[];   // 0x00000001417373B0

struct IHeap_1404E47D0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

inline void* operator new(unsigned long long nSize, IHeap_1404E47D0* pHeap) noexcept
{
    return pHeap->Alloc(nSize, 4);
}
inline void operator delete(void*, IHeap_1404E47D0*) noexcept
{
}

struct Row_1404E47D0
{
    Obj_1404E4080 aItems[10];
};

struct Base_1404E47D0 : sub_0000000140190540_Obj
{
    Base_1404E47D0(void* pFirst, void* pSecond)
    {
        sub_0000000140190540(this, pFirst, pSecond);
        pVtbl = g_00000001417373B0;
    }
};

struct Object_1404E47D0 : Base_1404E47D0
{
    void* p1A0;                             // 0x1A0
    void* p1A8;                             // 0x1A8
    void* p1B0;                             // 0x1B0
    Row_1404E47D0 tRow0;                    // 0x1B8
    Row_1404E47D0 tRow1;                    // 0x8E8
    Row_1404E47D0 tRow2;                    // 0x1018
    Row_1404E47D0 tRow3;                    // 0x1748
    Row_1404E47D0 tRow4;                    // 0x1E78
    void* p25A8;                            // 0x25A8
    int n25B0;                              // 0x25B0

    Object_1404E47D0(void* pFirst, void* pSecond)
        : Base_1404E47D0(pFirst, pSecond), p1A0(0), p1A8(0), p1B0(0), tRow0(), tRow1(), tRow2(), tRow3(), tRow4(), p25A8(0), n25B0(0)
    {
    }
};

// 0x00000001404E47D0
Object_1404E47D0* sub_00000001404E47D0(void* pOwner, void* pFirst, void* pSecond)
{
    return new (reinterpret_cast<IHeap_1404E47D0*>((char*)&g_0000000141A87F18)) Object_1404E47D0(pFirst, pSecond);
}
