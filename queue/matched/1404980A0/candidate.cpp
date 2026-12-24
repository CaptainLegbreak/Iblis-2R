
struct Obj_140497950
{
    char aData[0xB8];
    Obj_140497950();   // 0x0000000140497950
};

struct sub_00000001401597E0_Obj
{
    const void* pVtbl;
    char pad8[0x198];
};
sub_00000001401597E0_Obj* sub_00000001401597E0(sub_00000001401597E0_Obj* pThis, void* pFirst, void* pSecond);   // 0x00000001401597E0
// iblis: differs the base constructor reads only this; the two arguments are passed on in registers

extern const char g_000000014164A8C8[];   // 0x000000014164A8C8

struct IHeap_1404980A0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

inline void* operator new(unsigned long long nSize, IHeap_1404980A0* pHeap) noexcept
{
    return pHeap->Alloc(nSize, 4);
}
inline void operator delete(void*, IHeap_1404980A0*) noexcept
{
}

struct Row_1404980A0
{
    Obj_140497950 aItems[10];
};

struct Base_1404980A0 : sub_00000001401597E0_Obj
{
    Base_1404980A0(void* pFirst, void* pSecond)
    {
        sub_00000001401597E0(this, pFirst, pSecond);
        pVtbl = g_000000014164A8C8;
    }
};

struct Object_1404980A0 : Base_1404980A0
{
    void* p1A0;                             // 0x1A0
    void* p1A8;                             // 0x1A8
    void* p1B0;                             // 0x1B0
    Row_1404980A0 tRow0;                    // 0x1B8
    Row_1404980A0 tRow1;                    // 0x8E8
    Row_1404980A0 tRow2;                    // 0x1018
    Row_1404980A0 tRow3;                    // 0x1748
    Row_1404980A0 tRow4;                    // 0x1E78
    void* p25A8;                            // 0x25A8
    int n25B0;                              // 0x25B0

    Object_1404980A0(void* pFirst, void* pSecond)
        : Base_1404980A0(pFirst, pSecond), p1A0(0), p1A8(0), p1B0(0), tRow0(), tRow1(), tRow2(), tRow3(), tRow4(), p25A8(0), n25B0(0)
    {
    }
};

// 0x00000001404980A0
Object_1404980A0* sub_00000001404980A0(void* pOwner, void* pFirst, void* pSecond)
{
    return new (reinterpret_cast<IHeap_1404980A0*>((char*)&g_0000000141998D18)) Object_1404980A0(pFirst, pSecond);
}
