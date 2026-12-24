// Sends a text event to each listener of a list, in order, and stops at the first listener that says it has
// handled it; returns whether one did. The text comes in as UTF-8 and goes out as an ICU UnicodeString.

extern "C" long _InterlockedExchangeAdd(volatile long*, long);
#pragma intrinsic(_InterlockedExchangeAdd)

// ICU: a view of UTF-8 text.
struct StringPiece
{
    const char* pText;                      // 0x00
    int nLength;                            // 0x08
};

typedef void (*FreeFn140AF0C60)(void* pContext, void* pMemory);
extern FreeFn140AF0C60 g_0000000141F68458;   // 0x0000000141F68458
extern void* g_0000000141F68450;   // 0x0000000141F68450
extern "C" void __cdecl free(void* pMemory);   // 0x000000014157AA04
// iblis: differs a few files declare it without its argument
extern char g_00000001416EC0E8[];   // 0x00000001416EC0E8

// ICU: UTF-16 text, its array counted when it is on the heap. The vtable is spelled out (non-original) so that the
// inline default constructor and destructor store the image's vtable.
struct UnicodeString
{
    const void* const* pVtbl;               // 0x00
    short nFlags;                           // 0x08
    int nLength;                            // 0x0C
    int nCapacity;                          // 0x10
    wchar_t* pArray;                        // 0x18
    char aRest[0x40 - 0x20];
};
extern const void* const g_0000000141732068[];   // 0x0000000141732068

void sub_0000000140AC1A60(UnicodeString* pResult, StringPiece tText);   // 0x0000000140AC1A60
// iblis: differs the returned text as its hidden result pointer (with this file's plain text type)
void sub_0000000140AC19E0(UnicodeString* pText);   // 0x0000000140AC19E0
// iblis: differs the destructor as a function of the text
void sub_0000000140AC1B60(UnicodeString* pText, const UnicodeString* pOther, int bFastCopy);   // 0x0000000140AC1B60
// iblis: differs copyFrom on this file's text type

inline void uprv_free(void* pMemory)
{
    if (pMemory != g_00000001416EC0E8)
    {
        if (g_0000000141F68458)
            g_0000000141F68458(g_0000000141F68450, pMemory);
        else
            free(pMemory);
    }
}

// The inline destructor of the temporary text.
inline void DestroyText(UnicodeString* pText)
{
    pText->pVtbl = g_0000000141732068;
    if ((pText->nFlags & 4) && _InterlockedExchangeAdd((volatile long*)(pText->pArray - 2), -1) == 1)
    {
        uprv_free((int*)pText->pArray - 1);
    }
}

struct Listener_140326E70
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual bool IsHandled();               // 0x40
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void OnText(UnicodeString* pText);   // 0xB8
};

struct Entry_140326E70
{
    Listener_140326E70* pListener;          // 0x00
    void* pUnused;                          // 0x08
};

struct Listeners_140326E70
{
    void* pUnknown;                         // 0x00
    Entry_140326E70* pEntries;              // 0x08
    unsigned long long nEntries;            // 0x10

    bool Send(UnicodeString* pText)
    {
        Entry_140326E70* const pEnd = pEntries + nEntries;
        for (Entry_140326E70* pEntry = pEntries; pEntry != pEnd; ++pEntry)
        {
            pEntry->pListener->OnText(pText);
            if (pEntry->pListener->IsHandled() == true)
            {
                return true;
            }
        }
        return false;
    }
};

// 0x0000000140326E70
bool sub_0000000140326E70(Listeners_140326E70* pThis, const StringPiece* pText)
{
    // non-original: the lambda builds the piece member by member, which leaves the image's 12-byte copy and frame
    UnicodeString tConverted;
    sub_0000000140AC1A60(&tConverted, [&] { StringPiece t; t.pText = pText->pText; t.nLength = pText->nLength; return t; }());
    UnicodeString tText;
    tText.pVtbl = g_0000000141732068;
    tText.nFlags = 2;
    sub_0000000140AC1B60(&tText, &tConverted, 0);
    const bool bHandled = pThis->Send(&tText);
    sub_0000000140AC19E0(&tText);
    DestroyText(&tConverted);
    return bHandled;
}
