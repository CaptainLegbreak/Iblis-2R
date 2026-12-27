extern "C" unsigned long long __cdecl strlen(const char* p);
#pragma intrinsic(strlen)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

void String_000000014005D040(void* pTo, const void* pFrom);   // 0x000000014005D040
// iblis: differs called as a plain function, because the format constructor and the move belong to one class here

// Marks a text to be taken as it is, not as a format.
struct PlainText_1400C0220 { const char* pText; };

// A string with a 16-byte inline buffer.
struct String_0000000140B47220
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_0000000140B47220(const char* szFormat, ...);   // 0x0000000140B47220
    String_0000000140B47220(PlainText_1400C0220 tText)
    {
        sub_000000014005CDB0((String_1400357E0*)this, tText.pText, *tText.pText ? strlen(tText.pText) : 0);
    }
    __forceinline String_0000000140B47220(String_0000000140B47220&& other) { String_000000014005D040(this, &other); }
    ~String_0000000140B47220()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct WideRange_1400C0220 { const unsigned short* pNext; const unsigned short* pEnd; };
struct TextRange_1400C0220 { char* pNext; char* pEnd; };
void sub_00000001400C4D80(WideRange_1400C0220* pSource, TextRange_1400C0220* pTarget, int* pState, int nMaxBytes);   // 0x00000001400C4D80

static __forceinline void ConvertGlyph(char* szOut, const unsigned short& wGlyph, unsigned long long* pLength)
{
    WideRange_1400C0220 tSource = { &wGlyph, &wGlyph + 1 };
    TextRange_1400C0220 tTarget = { szOut, szOut + 7 };
    int nState = 0;
    sub_00000001400C4D80(&tSource, &tTarget, &nState, 8);
    if (pLength)
        *pLength = tTarget.pNext - szOut;
}

// Writes one wide character into the 8-byte text as UTF-8, with its end mark.
static __forceinline void SetGlyph(char (&szOut)[8], const unsigned short& wGlyph)
{
    unsigned long long nLength = 0; ConvertGlyph(szOut, wGlyph, &nLength); szOut[nLength] = 0;
}

// The text of a controller button: its own glyph, after the modifier button's and a plus sign when the modifier is held.
// 0x00000001400C0220
String_0000000140B47220 sub_00000001400C0220(int nGlyph, bool bModifier)
{
    const unsigned short wModifier = 0xE00D;
    char szModifier[8] = {};
    SetGlyph(szModifier, wModifier);
    const unsigned short wGlyph = (unsigned short)nGlyph;
    char szGlyph[8] = {};
    SetGlyph(szGlyph, wGlyph);
    return bModifier ? String_0000000140B47220("%s+%s", szModifier, szGlyph) : String_0000000140B47220(PlainText_1400C0220{ szGlyph });
}
