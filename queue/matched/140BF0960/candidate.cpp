struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A3AA8[];   // 0x00000001416A3AA8

typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

struct String_140BF0960
{
    String_140BF0960(const String_140BF0960& other)
    {
        sub_000000014005CDB0((String_1400357E0*)this, (const char*)other.pData, other.nLength);
    }

    char* pData;                                    // 0x00
    unsigned long long nLength;                     // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bInline : 1;
    char aInline[16];                               // 0x18
};

struct OptionalString_140BF0960
{
    OptionalString_140BF0960(const OptionalString_140BF0960& other) : bEngaged(other.bEngaged)
    {
        if (bEngaged)
            new (aStorage) String_140BF0960(*reinterpret_cast<const String_140BF0960*>(other.aStorage));
    }

    alignas(8) unsigned char aStorage[sizeof(String_140BF0960)];   // 0x00
    bool bEngaged;                                                  // 0x28
};

struct Base_140BF0960
{
    Base_140BF0960(const Base_140BF0960& other) : pVtbl(g_000000014162B7F8), p08(other.p08)
    {
    }

    const void* pVtbl;                              // 0x00
    void* p08;                                      // 0x08
};

struct Derived_140BF0960 : Base_140BF0960
{
    Derived_140BF0960(const Derived_140BF0960& other)
        : Base_140BF0960(other), tFirst(other.tFirst), n38(other.n38), tOptional(other.tOptional), tLast(other.tLast)
    {
        pVtbl = (const char*)g_00000001416A3AA8;
    }

    String_140BF0960 tFirst;                        // 0x10
    int n38;                                        // 0x38
    OptionalString_140BF0960 tOptional;             // 0x40
    String_140BF0960 tLast;                         // 0x70
};

// Copy-constructs the object into the given storage (a clone-into).
// 0x0000000140BF0960
Derived_140BF0960* sub_0000000140BF0960(const Derived_140BF0960* pThis, void* pWhere)
{
    return new (pWhere) Derived_140BF0960(*pThis);
}
