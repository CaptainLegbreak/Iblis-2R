struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141790880[];   // 0x0000000141790880

typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

struct String_140C6BDB0
{
    String_140C6BDB0(const String_140C6BDB0& other)
    {
        sub_000000014005CDA0((String_140035890*)this, (const char*)other.pData, other.nLength);
    }

    char* pData;                                    // 0x00
    unsigned long long nLength;                     // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bInline : 1;
    char aInline[16];                               // 0x18
};

struct OptionalString_140C6BDB0
{
    OptionalString_140C6BDB0(const OptionalString_140C6BDB0& other) : bEngaged(other.bEngaged)
    {
        if (bEngaged)
            new (aStorage) String_140C6BDB0(*reinterpret_cast<const String_140C6BDB0*>(other.aStorage));
    }

    alignas(8) unsigned char aStorage[sizeof(String_140C6BDB0)];   // 0x00
    bool bEngaged;                                                  // 0x28
};

struct Base_140C6BDB0
{
    Base_140C6BDB0(const Base_140C6BDB0& other) : pVtbl(g_0000000141717548), p08(other.p08)
    {
    }

    const void* pVtbl;                              // 0x00
    void* p08;                                      // 0x08
};

struct Derived_140C6BDB0 : Base_140C6BDB0
{
    Derived_140C6BDB0(const Derived_140C6BDB0& other)
        : Base_140C6BDB0(other), tFirst(other.tFirst), n38(other.n38), tOptional(other.tOptional), tLast(other.tLast)
    {
        pVtbl = (const char*)g_0000000141790880;
    }

    String_140C6BDB0 tFirst;                        // 0x10
    int n38;                                        // 0x38
    OptionalString_140C6BDB0 tOptional;             // 0x40
    String_140C6BDB0 tLast;                         // 0x70
};

// Copy-constructs the object into the given storage (a clone-into).
// 0x0000000140C6BDB0
Derived_140C6BDB0* sub_0000000140C6BDB0(const Derived_140C6BDB0* pThis, void* pWhere)
{
    return new (pWhere) Derived_140C6BDB0(*pThis);
}
