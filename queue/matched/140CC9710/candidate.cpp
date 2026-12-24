// iblis: tls:exe
// The character screen's back button: the slot goes to its last state, and the screen closes.
extern "C" unsigned long long __cdecl strlen(const char* szText);
#pragma intrinsic(strlen)
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct Message_140CC9710
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bOwned;                            // 0x18

    Message_140CC9710(unsigned long long nNewTarget, unsigned long long nNewEvent) : pData(nullptr), bOwned(true)
    {
        nTarget = nNewTarget;
        nEvent = nNewEvent;
    }
    ~Message_140CC9710()
    {
        if (pData)
            (&g_0000000141998D18)->Free(pData);
    }
    void SetText(const char* szText)
    {
        if (szText)
        {
            sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(this), szText, strlen(szText) + 1);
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
    virtual void Send(Message_140CC9710* pMessage);

    char pad08[0xB8 - 8];
    bool pending;                           // 0xB8
    bool bText;                             // 0xB9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
struct String_1400357E0;
struct sub_000000014005CC00_Handle;
void sub_000000014005CC00(sub_000000014005CC00_Handle* pThis);   // 0x000000014005CC00
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct AnimationName_140CC94D0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18
    AnimationName_140CC94D0(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), pText, nLength);
    }
    ~AnimationName_140CC94D0() { sub_000000014005CC00(reinterpret_cast<sub_000000014005CC00_Handle*>(this)); }
};
struct Animator_140495260;
void sub_0000000140495260(Animator_140495260* pAnimator, const AnimationName_140CC94D0* pName, int nMode);   // 0x0000000140495260

static unsigned char g_0000000141E759AC;   // 0x0000000141E759AC
static bool g_0000000141E759A7;   // 0x0000000141E759A7
// non-original: gives the two flags another writer, as the original file has
void SetFlags_140CC9710(bool bA, bool bB) { g_0000000141E759AC = bA; g_0000000141E759A7 = bB; }
extern bool g_0000000141E076A6;   // 0x0000000141E076A6

struct CharacterSlot_140CC9710
{
    void* pVtbl;                            // 0x000
    const char* szName;                     // 0x008
    char pad010[0x558 - 0x10];
    char tAnimator[0x13FC - 0x558];         // 0x558
    int nState;                             // 0x13FC
};
extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x00000001414DFC8C
// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static was tried and
// isn't equal: the compiler takes the block behind the guard for one that hardly ever runs and moves it to the end. The footer
// stands in a namespace for the same reason. The array's destructor runs from the function handed to atexit, 0x00000001415493B0.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)(void));   // 0x00000001414DFAEC
void sub_00000001415493B0();   // 0x00000001415493B0
inline void* operator new(unsigned long long, void* p) noexcept { return p; }
extern char g_00000001425313C0[160];   // 0x00000001425313C0
extern int g_0000000142531460;   // 0x0000000142531460
struct AnimationNames_140CC9710
{
    AnimationName_140CC94D0 aNames[4];

    AnimationNames_140CC9710() : aNames{ AnimationName_140CC94D0("CharSel_Unselected", 18), AnimationName_140CC94D0("CharSel_ToSelected", 18), AnimationName_140CC94D0("CharSel_Selected", 16), AnimationName_140CC94D0("CharSel_FromSelected", 20) } {}
};
// 0x140CC90F0, its recorded body (inlined here).
inline void SetState_140CC9710(CharacterSlot_140CC9710* pSlot, int nState)
{
    int nOld = pSlot->nState;
    if (nOld == 1 && nState != 1)
        g_0000000141E759AC = false;
    else if (nState == 1)
        g_0000000141E759AC = true;
    if (nOld == 3 && nState != 3)
        g_0000000141E759A7 = false;
    else if (nState == 3)
        g_0000000141E759A7 = true;
    pSlot->nState = nState;
    g_0000000141E076A6 = g_0000000141E759AC || g_0000000141E759A7;
    if (g_0000000142531460 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000142531460);
        if (g_0000000142531460 == -1)
        {
            new (g_00000001425313C0) AnimationNames_140CC9710();
            atexit(sub_00000001415493B0);
            crt::_Init_thread_footer(&g_0000000142531460);
        }
    }
    const AnimationName_140CC94D0* s_aAnimations = reinterpret_cast<AnimationName_140CC94D0*>(g_00000001425313C0);
    sub_0000000140495260((Animator_140495260*)pSlot->tAnimator, &s_aAnimations[nState], nState == 0 ? 2 : 0);
}

// 0x0000000140CC9710
void sub_0000000140CC9710(CharacterSlot_140CC9710* pSlot)
{
    if (g_0000000141E076A8)
        g_0000000141E076A8->pending = true;
    SetState_140CC9710(pSlot, 3);
    const unsigned long long nEvent = sub_000000014005FAB0("nselect", 0xAF64084C86023750ull);
    Message_140CC9710 tMessage(sub_000000014005FAB0("haracterCreate", 0xAF63FE4C86022652ull), nEvent);
    tMessage.SetText(pSlot->szName);
    if (g_0000000141E076A8)
        g_0000000141E076A8->Send(&tMessage);
}
