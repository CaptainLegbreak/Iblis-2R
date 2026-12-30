// iblis: tls:exe
typedef unsigned short U16;
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
extern "C" unsigned long long __cdecl strlen(const char* p);
#pragma intrinsic(strlen)

#pragma pack(push, 1)
struct Binding
{
    unsigned action;                        // 0x00
    U16 key;                                // 0x04
    unsigned mode;                          // 0x06
};
#pragma pack(pop)

extern Binding g_00000001418FA580[138];   // 0x00000001418FA580
extern Binding g_00000001418F87D0[138];   // 0x00000001418F87D0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
void* sub_0000000140084AD0(void* pThis, const char* szFormat, ...);   // 0x0000000140084AD0

// A string with a 32-byte inline buffer.
struct String_140130810
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[32];                       // 0x18

    __forceinline String_140130810() { nSize = 0; pData = aBuffer; bNotOwned = 1; nCapacity = 31; pData[0] = 0; }
    ~String_140130810()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    __forceinline void Set(const char* pText) { ((String_1400357E0*)this)->assign(pText, *pText ? strlen(pText) : 0); }
};

inline void* operator new(unsigned long long, void* p) noexcept { return p; }
template <typename T>
struct Span
{
    T* pCur;                                // 0x00
    T* pEnd;                                // 0x08
};
struct State_BC9CC0 { unsigned int nValue; };
int sub_00000001400C4D80(Span<const unsigned short>* pSource, Span<char>* pDest, State_BC9CC0* pState, int nFlags);   // 0x00000001400C4D80
static __forceinline void ConvertGlyph(char* szOut, const unsigned short& wGlyph, unsigned long long* pLength)
{
    Span<const unsigned short> tSource = { &wGlyph, &wGlyph + 1 };
    Span<char> tTarget = { szOut, szOut + 7 };
    State_BC9CC0 tState = { 0 };
    sub_00000001400C4D80(&tSource, &tTarget, &tState, 8);
    if (pLength)
        *pLength = tTarget.pCur - szOut;
}
// Writes one wide character into the 8-byte text as UTF-8, with its end mark.
static __forceinline void SetGlyph(char (&szOut)[8], const unsigned short& wGlyph)
{
    unsigned long long nLength = 0; ConvertGlyph(szOut, wGlyph, &nLength); szOut[nLength] = 0;
}

struct Owner_1620A0;
int sub_0000000140135E60(Owner_1620A0* p, unsigned int channel, unsigned int id);   // 0x0000000140135E60
void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0
struct D2InputState { char data[0xE40]; };
extern D2InputState g_0000000141E99E90;   // 0x0000000141E99E90
// iblis: differs only its address is used here, as the controller state the reader takes
extern int g_PlayerIndex;   // 0x0000000141DD2314
struct Initializer_140130810
{
    Initializer_140130810()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};
static __forceinline D2InputState* INPUT_GetState()
{
    static Initializer_140130810 s_tInit;
    return &g_0000000141E99E90;
}

const char* sub_000000014012F820(unsigned int nCommand, int nSlot);   // 0x000000014012F820
const char* sub_00000001401301F0(unsigned int nCommand, int nSlot);   // 0x00000001401301F0
void* sub_0000000140130620(unsigned int nCommand, unsigned int nSlot);   // 0x0000000140130620
void* sub_00000001401306E0(int nCommand, int nSlot);   // 0x00000001401306E0

__forceinline void Find(U16& key, Binding* first, Binding* last, unsigned action, unsigned mode)
{
    for (Binding* p = first; reinterpret_cast<long long>(p) < reinterpret_cast<long long>(last); ++p)
    {
        if (p->action == action && p->mode == mode)
        {
            key = p->key;
            return;
        }
    }
}
static __forceinline bool IsControllerSlot(int nSlot) { return nSlot == 2 || nSlot == 3 || nSlot == 4 || nSlot == 5; }
static __forceinline U16 GetKey(unsigned int nCommand, int nSlot)
{
    U16 key = 0xFFFF;
    if (IsControllerSlot(nSlot))
        Find(key, g_00000001418F87D0, g_00000001418F87D0 + 138, nCommand, nSlot);
    else
        Find(key, g_00000001418FA580, g_00000001418FA580 + 138, nCommand, nSlot);
    return key;
}
// The key code of the modifier in the top four bits: Shift, Ctrl or Alt.
static __forceinline U16 GetModifierKey(U16 wKey)
{
    switch (wKey & 0xF000)
    {
    case 0x1000:
        return 0x10;
    case 0x2000:
        return 0x11;
    case 0x4000:
        return 0x12;
    }
    return 0xFFFF;
}

extern String_140130810 g_0000000141E99E50;   // 0x0000000141E99E50
// iblis: differs the string object itself: this function owns it
void sub_0000000141521EF0();   // 0x0000000141521EF0
// The function's own static text; written out by hand, because the compiler turns its constructor into constant data.
struct Text_140130810
{
    __forceinline Text_140130810()
    {
        new (&g_0000000141E99E50) String_140130810;
        atexit(sub_0000000141521EF0);
    }
};

// The display text of the key or button that is bound to a command, with its modifier in front.
// 0x0000000140130810
const char* sub_0000000140130810(unsigned int nCommand, int nSlot, bool bShort)
{
    const U16 wKey = GetKey(nCommand, nSlot);
    static Text_140130810 s_tInit;
    if (IsControllerSlot(nSlot))
    {
        if (wKey != 0xFFFF)
        {
            const U16 wGlyph = (U16)sub_0000000140135E60((Owner_1620A0*)INPUT_GetState(), g_PlayerIndex, wKey);
            char szGlyph[8] = {};
            SetGlyph(szGlyph, wGlyph);
            g_0000000141E99E50.Set(szGlyph);
        }
    }
    else if (wKey == 0xFFFF || GetModifierKey(wKey) == 0xFFFF)
        g_0000000141E99E50.Set(bShort ? sub_00000001401301F0(nCommand, nSlot) : sub_000000014012F820(nCommand, nSlot));
    else
    {
        const char* const szKey = bShort ? sub_00000001401301F0(nCommand, nSlot) : sub_000000014012F820(nCommand, nSlot);
        const void* const szModifier = bShort ? sub_00000001401306E0(nCommand, nSlot) : sub_0000000140130620(nCommand, nSlot);
        sub_0000000140084AD0(&g_0000000141E99E50, "%s+%s", szModifier, szKey);
    }
    return g_0000000141E99E50.pData;
}
