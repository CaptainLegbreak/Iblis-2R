struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct String_00000001400376C0;
String_14007A040* sub_0000000140B4AD00(String_00000001400376C0* pResult, int nValue);   // 0x0000000140B4AD00
// iblis: differs returns pResult in rax, which the caller hands on
String_14007A040* sub_0000000140B4B200(String_00000001400376C0* pResult, float fValue);   // 0x0000000140B4B200
// iblis: differs returns pResult in rax, which the caller hands on

double sub_00000001414F5C50(const char* szText);   // 0x00000001414F5C50
// iblis: differs atof: the verified unit declares it as a void forwarder; here its double result is read
int atoi(const char* szText);   // 0x00000001414E7C80
extern "C" int __cdecl isdigit(int c);
extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)

struct CVar_14075DB60
{
    const char* szName;                     // 0x00
    char unk0x08[0x78 - 0x08];
    unsigned int nFlags;                    // 0x78
    int nRevision;                          // 0x7C
    float fMin;                             // 0x80
    float fMax;                             // 0x84
    String_14007A040 tValue;                // 0x88
    float fValue;                           // 0xB0
    int nValue;                             // 0xB4
};

inline const float& Clamp(const float& f, const float& fMin, const float& fMax)
{
    return f < fMin ? fMin : fMax < f ? fMax : f;
}
inline void Assign(String_14007A040& t, const char* sz)
{
    if (*sz)
        ((String_1400357E0*)&t)->assign(sz, strlen(sz));
    else
        ((String_1400357E0*)&t)->assign(sz, 0);
}
inline void Parse(CVar_14075DB60* pCVar)
{
    pCVar->fValue = (float)sub_00000001414F5C50(pCVar->tValue.pData);
    pCVar->nValue = atoi(pCVar->tValue.pData);
    pCVar->nFlags |= 0x10000;
}
inline void Free(String_14007A040& t)
{
    if ((t.nCapacity & 0x8000000000000000ULL) == 0)
    {
        void* pMemory = t.pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}
// Sets a cvar from a number: clamps it to the cvar's range when it has one and stores its text as the value.
inline void SetNumber(CVar_14075DB60* pCVar, float f)
{
    if (pCVar->fMin != pCVar->fMax)
        f = Clamp(f, pCVar->fMin, pCVar->fMax);
    String_14007A040& tValue = pCVar->tValue;
    for (int nOnce = 1; nOnce < 2; ++nOnce) {}   // non-original: an empty loop that leaves no code; it only swaps xmm2 and xmm3 above
    String_14007A040 tText;
    tValue.MoveFrom((float)(int)f == f ? *sub_0000000140B4AD00((String_00000001400376C0*)&tText, (int)f) : *sub_0000000140B4B200((String_00000001400376C0*)&tText, f));
    Free(tText);
    Parse(pCVar);
}

// Sets a cvar from its text: a number is clamped to the cvar's range when it has one, anything else is stored as it stands.
// Then the text is read as a float and an int, and the cvar is marked changed.
// 0x000000014075DC40
void sub_000000014075DC40(CVar_14075DB60* pCVar, const char* szValue)
{
    if ((isdigit(*szValue) || sub_00000001414F5C50(szValue) != 0.0) && pCVar->fMin != pCVar->fMax)
        SetNumber(pCVar, Clamp((float)sub_00000001414F5C50(szValue), pCVar->fMin, pCVar->fMax));
    else
        Assign(pCVar->tValue, szValue);
    Parse(pCVar);
}
