// iblis: tls:exe
// Changes the state of a character slot on the character select screen and plays the animation that goes with it.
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
void SetFlags_140D4CE70(bool bA, bool bB) { g_0000000141F64C1C = bA; g_0000000141F64C17 = bB; }
extern bool g_0000000141EF690E;   // 0x0000000141EF690E

struct CharacterSlot_140D4CE70
{
    char pad000[0x558];
    char tAnimator[0x13FC - 0x558];         // 0x558
    int nState;                             // 0x13FC
};
// 0x0000000140D4CE70
void sub_0000000140D4CE70(CharacterSlot_140D4CE70* pSlot, int nState)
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
    static AnimationName_140D4D250 s_aAnimations[4] = {
        AnimationName_140D4D250("CharSel_Unselected", 18),
        AnimationName_140D4D250("CharSel_ToSelected", 18),
        AnimationName_140D4D250("CharSel_Selected", 16),
        AnimationName_140D4D250("CharSel_FromSelected", 20),
    };
    sub_00000001404E1A40((Animator_1404E1A40*)pSlot->tAnimator, &s_aAnimations[nState], nState == 0 ? 2 : 0);
}
