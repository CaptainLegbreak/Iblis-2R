// iblis: tls:exe
// Changes the state of a character slot on the character select screen and plays the animation that goes with it.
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
void SetFlags_140CC90F0(bool bA, bool bB) { g_0000000141E759AC = bA; g_0000000141E759A7 = bB; }
extern bool g_0000000141E076A6;   // 0x0000000141E076A6

struct CharacterSlot_140CC90F0
{
    char pad000[0x558];
    char tAnimator[0x13FC - 0x558];         // 0x558
    int nState;                             // 0x13FC
};
// 0x0000000140CC90F0
void sub_0000000140CC90F0(CharacterSlot_140CC90F0* pSlot, int nState)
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
    static AnimationName_140CC94D0 s_aAnimations[4] = {
        AnimationName_140CC94D0("CharSel_Unselected", 18),
        AnimationName_140CC94D0("CharSel_ToSelected", 18),
        AnimationName_140CC94D0("CharSel_Selected", 16),
        AnimationName_140CC94D0("CharSel_FromSelected", 20),
    };
    sub_0000000140495260((Animator_140495260*)pSlot->tAnimator, &s_aAnimations[nState], nState == 0 ? 2 : 0);
}
