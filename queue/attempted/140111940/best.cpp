inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

// A JSON value (16 bytes): strings keep their length and a 48-bit pointer, with type flags in the top 16 bits.
struct String_14006BE20
{
    union
    {
        struct
        {
            unsigned int nLength;           // 0x00
            unsigned int nPad;              // 0x04
            unsigned long long nPointer;    // 0x08 (low 48 bits)
        };
        struct
        {
            char aInline[0x0D];             // 0x00
            signed char nInlineSpare;       // 0x0D
            unsigned short wFlags;          // 0x0E
        };
    };
};

struct Member_140111940
{
    String_14006BE20 tName;                 // 0x00
    String_14006BE20 tValue;                // 0x10
};

struct Object_140111940
{
    unsigned int nCount;                    // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned long long nMembers;            // 0x08 (low 48 bits)

    Member_140111940* MemberBegin() const { return (Member_140111940*)(nMembers & 0xFFFFFFFFFFFFull); }
    Member_140111940* MemberEnd() const { return MemberBegin() + nCount; }
};

bool sub_000000014006BE20(const String_14006BE20* pLeft, const String_14006BE20* pRight);   // 0x000000014006BE20

extern unsigned char g_0000000141F68530[16];   // 0x0000000141F68530

inline unsigned int StrLen_140111940(const char* sz)
{
    const char* p = sz;
    while (*p)
        ++p;
    return (unsigned int)(p - sz);
}

// Looks a member up by name and returns its value, or a reset null value when the object has no such member.
// 0x0000000140111940
String_14006BE20* sub_0000000140111940(Object_140111940* pThis, const char* szName)
{
    String_14006BE20 tName = {};
    tName.wFlags = 0x405;
    tName.nPointer = (tName.nPointer & 0xFFFF000000000000ull) | (unsigned long long)szName;
    tName.nLength = StrLen_140111940(szName);
    Member_140111940* pMember = pThis->MemberBegin();
    for (; pMember != pThis->MemberEnd(); ++pMember)
        if (sub_000000014006BE20(&tName, &pMember->tName))
            break;
    if (pMember != pThis->MemberEnd())
        return &pMember->tValue;
    return new (g_0000000141F68530) String_14006BE20();
}
