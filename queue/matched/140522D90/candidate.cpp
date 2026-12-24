inline void* operator new(size_t, void* p) noexcept { return p; }
extern "C" int __iso_volatile_load32(const volatile int*);
extern "C" long _InterlockedCompareExchange(volatile long*, long, long);
struct Control_140522D90 { void* pVtable; volatile long refs;
    bool TryAddRef();
};
inline bool Control_140522D90::TryAddRef()
{
    long count = __iso_volatile_load32(reinterpret_cast<volatile int*>(&refs));
    while (count)
    {
        long old = _InterlockedCompareExchange(&refs, count + 1, count);
        if (old == count)
            return true;
        count = old;
    }
    return false;
}
struct sub_00000001404E4AF0_Object
{
    unsigned char aUnknown00[0xB8];
    unsigned char nState;
    unsigned char aUnknownB9[7];
    unsigned char aMember[8];
};
struct Handle_140522D90
{
    void* ptr;
    Control_140522D90* control;
    Handle_140522D90() = default;
    Handle_140522D90(const Handle_140522D90& src) : ptr(src.ptr), control(src.control)
    {
        if (control && !control->TryAddRef())
            ptr = nullptr;
    }
};
struct Copy_140522D90 : sub_00000001404E4AF0_Object
{
    char pad[0x40];
    Handle_140522D90 handle;
    int value;
    Copy_140522D90(const Copy_140522D90& src);
};
void Payload_14025E210(sub_00000001404E4AF0_Object*, const sub_00000001404E4AF0_Object*); // 0x1400F2880
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_000000014050DEF0(void*, const void*); // 0x14050DEF0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x0000000140522D90
Copy_140522D90::Copy_140522D90(const Copy_140522D90& src)
{
    Payload_14025E210(this, &src);
    this->nState = src.nState;
    sub_000000014050DEF0(this->aMember, src.aMember);
    new (&handle) Handle_140522D90(src.handle);
    this->value = src.value;
}
