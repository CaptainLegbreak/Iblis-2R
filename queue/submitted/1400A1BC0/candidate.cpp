// Puts the game's panels back to where they are at the start of a game: closes the skill panels, forgets which panels are
// open and what the player holds, and saves the running setting.
#include <string.h>
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x00000001400649B0
inline unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_00000001400649B0(szName, 0xCBF29CE484222325ull);
}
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
struct Message_1400A1BC0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bOwned;                            // 0x18

    Message_1400A1BC0(unsigned long long nNewTarget, unsigned long long nNewEvent) : pData(nullptr), bOwned(true)
    {
        nTarget = nNewTarget;
        nEvent = nNewEvent;
    }
    void Free()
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
    virtual void Send(Message_1400A1BC0* pMessage);

    char pad08[0xB8 - 8];
    bool pending;                           // 0xB8
    bool bText;                             // 0xB9
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
struct Settings_077F30;
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
bool sub_000000014008C7B0();   // 0x000000014008C7B0
extern unsigned char g_0000000141EDB060[0x29];   // 0x0000000141EDB060
extern unsigned char g_0000000141EDB028[0x29];   // 0x0000000141EDB028
extern unsigned short g_000000014198C8A4;   // 0x000000014198C8A4
void sub_0000000140178B50();   // 0x0000000140178B50
void sub_0000000140178A30();   // 0x0000000140178A30
extern bool g_0000000141EDAEA1;   // 0x0000000141EDAEA1
extern void* g_0000000141E148C8;   // 0x0000000141E148C8
extern unsigned long long g_0000000141E148D0;   // 0x0000000141E148D0
void sub_0000000140195360(int nValue);   // 0x0000000140195360
void sub_000000014014EA40(unsigned int nPlayer);   // 0x000000014014EA40
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
bool sub_00000001407CCEB0(const char* szName, unsigned int nValue);   // 0x00000001407CCEB0
extern int g_0000000141EC1670;   // 0x0000000141EC1670
struct ScrambledPtr_1400A1BC0
{
    unsigned long long nValue;

    static unsigned long long Scramble(unsigned long long n) { return (n - 0x2E146168FAE811E3ull) ^ 0xE0A9CE9A68C4DDF4ull; }
    static unsigned long long Unscramble(unsigned long long n) { return (n ^ 0xE0A9CE9A68C4DDF4ull) + 0x2E146168FAE811E3ull; }

    void* Exchange(void* pNew)
    {
        unsigned long long nOld = nValue;
        nValue = Scramble(reinterpret_cast<unsigned long long>(pNew));
        return reinterpret_cast<void*>(Unscramble(nOld));
    }
};
static ScrambledPtr_1400A1BC0 g_00000001419E95B8;   // 0x00000001419E95B8
// iblis: differs the same object under the type this unit uses
static int g_00000001419E95C0;   // 0x00000001419E95C0
static float g_00000001419E95C8;   // 0x00000001419E95C8
static char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

char* sub_00000001400D4F90();   // 0x00000001400D4F90
// iblis: differs this unit uses the type it needs of it
struct ObjectDesc_1400D7D30;
struct ObjectOwner_1400D7D30;
bool sub_00000001400D7D30(const ObjectDesc_1400D7D30* pDesc, void* pUnused, ObjectOwner_1400D7D30* pOwner);   // 0x00000001400D7D30
void sub_000000014015EF90();   // 0x000000014015EF90

// The same steps as the function 0x1400A1E60.
// Clears the scrambled pointer and the timer, sets the mode to 7 (0 when the
// feature is off), refreshes the two panels when a pointer was held, then runs the update.
inline void ClearHeld_1400A1BC0()
{
    void* pOld = g_00000001419E95B8.Exchange(nullptr);
    g_00000001419E95C8 = 0.0f;
    if (!g_0000000141EBE4B7)
    {
        g_00000001419E95C0 = 0;
    }
    else
    {
        g_00000001419E95C0 = 7;
        if (pOld)
        {
            char* pState = sub_00000001400D4F90();
            if (g_0000000141EBE4B7)
                sub_00000001400D7D30((const ObjectDesc_1400D7D30*)(pState + 0x13F4), nullptr, (ObjectOwner_1400D7D30*)(pState + 0xDF40));
        }
    }
    sub_000000014015EF90();
}
struct Row_1400A1BC0
{
    char pad00[0x18];
    bool b18;                               // 0x18
    bool b19;                               // 0x19
    char pad1A[6];
};
inline const char* GetPanelName_1400A1BC0(const char* szName)
{
    if (!g_0000000141E11688)
        sub_000000014008C7B0();
    return szName;
}
// 0x00000001400A1BC0
void sub_00000001400A1BC0()
{
{    const unsigned long long nEvent = HashName("UnloadPanel");
    Message_1400A1BC0 tMessage(HashName("PanelManager"), nEvent);
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tMessage), GetPanelName_1400A1BC0("SkillSelect"), 12);
    tMessage.bOwned = true;
    if (g_0000000141EF6910)
        g_0000000141EF6910->Send(&tMessage);
    tMessage.Free();
    const unsigned long long nEventNext = HashName("UnloadPanel");
    Message_1400A1BC0 tMessageNext(HashName("PanelManager"), nEventNext);
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tMessageNext), GetPanelName_1400A1BC0("SkillsTreePanel"), 16);
    tMessageNext.bOwned = true;
    if (g_0000000141EF6910)
        g_0000000141EF6910->Send(&tMessageNext);
    tMessageNext.Free();
}
    for (int i = 0; i < 0x29; ++i)
    {
        g_0000000141EDB060[i] = 0;
        g_0000000141EDB028[i] = 0;
    }
    g_000000014198C8A4 = 0xFFFF;
    sub_0000000140178B50();
    sub_0000000140178A30();
    g_0000000141EDAEA1 = false;
    for (unsigned long long i = 0; i < g_0000000141E148D0; ++i)
    {
        static_cast<Row_1400A1BC0*>(g_0000000141E148C8)[i].b18 = false;
        static_cast<Row_1400A1BC0*>(g_0000000141E148C8)[i].b19 = false;
    }
    sub_0000000140195360(0);
    sub_000000014014EA40(g_PlayerIndex);
    sub_00000001407CCEB0("Always Run", g_0000000141EC1670);
    ClearHeld_1400A1BC0();
}
