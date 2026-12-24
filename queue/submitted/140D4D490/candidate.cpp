// iblis: tls:exe
// The character screen's back button: the slot goes to its last state, and the screen closes.
extern "C" unsigned long long __cdecl strlen(const char* szText);
#pragma intrinsic(strlen)
unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct Message_140D4D490
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bOwned;                            // 0x18

    Message_140D4D490(unsigned long long nNewTarget, unsigned long long nNewEvent) : pData(nullptr), bOwned(true)
    {
        nTarget = nNewTarget;
        nEvent = nNewEvent;
    }
    ~Message_140D4D490()
    {
        if (pData)
            (&g_0000000141A87F18)->Free(pData);
    }
    void SetText(const char* szText)
    {
        if (szText)
        {
            sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(this), szText, strlen(szText) + 1);
            bOwned = true;
        }
    }
};
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Message_140D4D490* pMessage);

    char pad08[0xB8 - 8];
    bool pending;                           // 0xB8
    bool bText;                             // 0xB9
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
struct String_140035890;
struct sub_000000014005CBF0_Handle;
void sub_000000014005CBF0(sub_000000014005CBF0_Handle* pThis);   // 0x000000014005CBF0
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct AnimationName_140D4D250
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18
    AnimationName_140D4D250(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), pText, nLength);
    }
    ~AnimationName_140D4D250() { sub_000000014005CBF0(reinterpret_cast<sub_000000014005CBF0_Handle*>(this)); }
};
struct Animator_1404E1A40;
void sub_00000001404E1A40(Animator_1404E1A40* pAnimator, const AnimationName_140D4D250* pName, int nMode);   // 0x00000001404E1A40

static unsigned char g_0000000141F64C1C;   // 0x0000000141F64C1C
static bool g_0000000141F64C17;   // 0x0000000141F64C17
// non-original: gives the two flags another writer, as the original file has
void SetFlags_140D4D490(bool bA, bool bB) { g_0000000141F64C1C = bA; g_0000000141F64C17 = bB; }
extern bool g_0000000141EF690E;   // 0x0000000141EF690E

struct CharacterSlot_140D4D490
{
    void* pVtbl;                            // 0x000
    const char* szName;                     // 0x008
    char pad010[0x558 - 0x10];
    char tAnimator[0x13FC - 0x558];         // 0x558
    int nState;                             // 0x13FC
};
extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x000000014156E2CC
// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static was tried and
// isn't equal: the compiler takes the block behind the guard for one that hardly ever runs and moves it to the end. The footer
// stands in a namespace for the same reason. The array's destructor runs from the function handed to atexit, 0x00000001415D7BD0.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}
extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)(void));   // 0x000000014156E12C
void sub_00000001415D7BD0();   // 0x00000001415D7BD0
inline void* operator new(unsigned long long, void* p) noexcept { return p; }
extern char g_0000000142620F20[160];   // 0x0000000142620F20
extern int g_0000000142620FC0;   // 0x0000000142620FC0
struct AnimationNames_140D4D490
{
    AnimationName_140D4D250 aNames[4];

    AnimationNames_140D4D490() : aNames{ AnimationName_140D4D250("CharSel_Unselected", 18), AnimationName_140D4D250("CharSel_ToSelected", 18), AnimationName_140D4D250("CharSel_Selected", 16), AnimationName_140D4D250("CharSel_FromSelected", 20) } {}
};
// 0x140D4CE70, its recorded body (inlined here).
inline void SetState_140D4D490(CharacterSlot_140D4D490* pSlot, int nState)
{
    int nOld = pSlot->nState;
    if (nOld == 1 && nState != 1)
        g_0000000141F64C1C = false;
    else if (nState == 1)
        g_0000000141F64C1C = true;
    if (nOld == 3 && nState != 3)
        g_0000000141F64C17 = false;
    else if (nState == 3)
        g_0000000141F64C17 = true;
    pSlot->nState = nState;
    g_0000000141EF690E = g_0000000141F64C1C || g_0000000141F64C17;
    if (g_0000000142620FC0 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000142620FC0);
        if (g_0000000142620FC0 == -1)
        {
            new (g_0000000142620F20) AnimationNames_140D4D490();
            atexit(sub_00000001415D7BD0);
            crt::_Init_thread_footer(&g_0000000142620FC0);
        }
    }
    const AnimationName_140D4D250* s_aAnimations = reinterpret_cast<AnimationName_140D4D250*>(g_0000000142620F20);
    sub_00000001404E1A40((Animator_1404E1A40*)pSlot->tAnimator, &s_aAnimations[nState], nState == 0 ? 2 : 0);
}

// 0x0000000140D4D490
void sub_0000000140D4D490(CharacterSlot_140D4D490* pSlot)
{
    if (g_0000000141EF6910)
        g_0000000141EF6910->pending = true;
    SetState_140D4D490(pSlot, 3);
    const unsigned long long nEvent = sub_00000001400649B0("nselect", 0xAF64084C86023750ull);
    Message_140D4D490 tMessage(sub_00000001400649B0("haracterCreate", 0xAF63FE4C86022652ull), nEvent);
    tMessage.SetText(pSlot->szName);
    if (g_0000000141EF6910)
        g_0000000141EF6910->Send(&tMessage);
}
