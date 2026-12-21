inline void* operator new(size_t, void* p) noexcept { return p; }
extern "C" int __iso_volatile_load32(const volatile int*);
extern "C" long _InterlockedCompareExchange(volatile long*, long, long);
struct Control_140591720 { void* pVtable; volatile long refs;
    bool TryAddRef();
};
inline bool Control_140591720::TryAddRef()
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
struct sub_00000001405533A0_Object
{
    unsigned char aUnknown00[0xB8];
    unsigned char nState;
    unsigned char aUnknownB9[7];
    unsigned char aMember[8];
};
struct Handle_140591720
{
    void* ptr;
    Control_140591720* control;
    Handle_140591720() = default;
    Handle_140591720(const Handle_140591720& src) : ptr(src.ptr), control(src.control)
    {
        if (control && !control->TryAddRef())
            ptr = nullptr;
    }
};
struct Copy_140591720 : sub_00000001405533A0_Object
{
    char pad[0x40];
    Handle_140591720 handle;
    int value;
    Copy_140591720(const Copy_140591720& src);
};
void Payload_1402A5F60(sub_00000001405533A0_Object*, const sub_00000001405533A0_Object*); // 0x140111C30
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_000000014057C900(void*, const void*); // 0x14057C900
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x0000000140591720
Copy_140591720::Copy_140591720(const Copy_140591720& src)
{
    Payload_1402A5F60(this, &src);
    this->nState = src.nState;
    sub_000000014057C900(this->aMember, src.aMember);
    new (&handle) Handle_140591720(src.handle);
    this->value = src.value;
}
