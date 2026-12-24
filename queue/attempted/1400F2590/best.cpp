inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

// A JSON value (16 bytes): strings keep their length and a 48-bit pointer, with type flags in the top 16 bits.
struct String_140066B50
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

struct Member_1400F2590
{
    String_140066B50 tName;                 // 0x00
    String_140066B50 tValue;                // 0x10
};

struct Object_1400F2590
{
    unsigned int nCount;                    // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned long long nMembers;            // 0x08 (low 48 bits)

    Member_1400F2590* MemberBegin() const { return (Member_1400F2590*)(nMembers & 0xFFFFFFFFFFFFull); }
    Member_1400F2590* MemberEnd() const { return MemberBegin() + nCount; }
};

bool sub_0000000140066B50(const String_140066B50* pLeft, const String_140066B50* pRight);   // 0x0000000140066B50

extern unsigned char g_0000000141E792B8[16];   // 0x0000000141E792B8

inline unsigned int StrLen_1400F2590(const char* sz)
{
    const char* p = sz;
    while (*p)
        ++p;
    return (unsigned int)(p - sz);
}

// Looks a member up by name and returns its value, or a reset null value when the object has no such member.
// 0x00000001400F2590
String_140066B50* sub_00000001400F2590(Object_1400F2590* pThis, const char* szName)
{
    String_140066B50 tName = {};
    tName.wFlags = 0x405;
    tName.nPointer = (tName.nPointer & 0xFFFF000000000000ull) | (unsigned long long)szName;
    tName.nLength = StrLen_1400F2590(szName);
    Member_1400F2590* pMember = pThis->MemberBegin();
    for (; pMember != pThis->MemberEnd(); ++pMember)
        if (sub_0000000140066B50(&tName, &pMember->tName))
            break;
    if (pMember != pThis->MemberEnd())
        return &pMember->tValue;
    return new (g_0000000141E792B8) String_140066B50();
}
