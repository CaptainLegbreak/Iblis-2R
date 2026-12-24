struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

struct String_14011AB00
{
    String_14011AB00(String_14011AB00&& other)
    {
        if (!other.bInline)
        {
            pData = other.pData;
            bInline = 0;
            nLength = other.nLength;
            nCapacity = other.nCapacity;
            other.pData = other.aInline;
            other.nLength = 0;
            other.nCapacity = 15;
            other.bInline = 1;
            *other.pData = 0;
        }
        else
        {
            sub_000000014005CDB0((String_1400357E0*)this, (const char*)other.pData, other.nLength);
        }
    }

    char* pData;                                    // 0x00
    unsigned long long nLength;                     // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bInline : 1;
    char aInline[16];                               // 0x18
};

struct sub_000000014011AB00_Object
{
    sub_000000014011AB00_Object(sub_000000014011AB00_Object&& other);

    alignas(8) unsigned char aStorage[sizeof(String_14011AB00)];   // 0x00
    bool bEngaged;                                                  // 0x28
};

// Move constructor of an optional string: takes the other's heap buffer, or copies its inline text.
// 0x000000014011AB00
sub_000000014011AB00_Object::sub_000000014011AB00_Object(sub_000000014011AB00_Object&& other) : bEngaged(other.bEngaged)
{
    if (bEngaged)
        new (aStorage) String_14011AB00(static_cast<String_14011AB00&&>(*reinterpret_cast<String_14011AB00*>(other.aStorage)));
}
