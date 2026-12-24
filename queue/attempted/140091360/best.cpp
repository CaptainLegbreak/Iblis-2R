// Puts the game's panels back to where they are at the start of a game: closes the skill panels, forgets which panels are
// open and what the player holds, and saves the running setting.
#include <string.h>
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x000000014005FAB0
inline unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_000000014005FAB0(szName, 0xCBF29CE484222325ull);
}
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
struct Message_140091360
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bOwned;                            // 0x18

    Message_140091360(unsigned long long nNewTarget, unsigned long long nNewEvent) : pData(nullptr), bOwned(true)
    {
        nTarget = nNewTarget;
        nEvent = nNewEvent;
    }
    void Free()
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
    virtual void Send(Message_140091360* pMessage);

    char pad08[0xB8 - 8];
    bool pending;                           // 0xB8
    bool bText;                             // 0xB9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
struct Settings_077F30;
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
bool sub_000000014007D670();   // 0x000000014007D670
extern unsigned char g_0000000141DEBDF8[0x29];   // 0x0000000141DEBDF8
extern unsigned char g_0000000141DEBDB8[0x29];   // 0x0000000141DEBDB8
extern unsigned short g_000000014189D814;   // 0x000000014189D814
void sub_0000000140149A20();   // 0x0000000140149A20
void sub_0000000140149900();   // 0x0000000140149900
extern bool g_0000000141EDAEA1;   // 0x0000000141EDAEA1
extern void* g_0000000141D25648;   // 0x0000000141D25648
extern unsigned long long g_0000000141D25650;   // 0x0000000141D25650
void sub_000000014015E570(int nValue);   // 0x000000014015E570
void sub_0000000140123720(unsigned int nPlayer);   // 0x0000000140123720
extern int g_PlayerIndex;   // 0x0000000141DD2314
bool sub_000000014075BF80(const char* szName, unsigned int nValue);   // 0x000000014075BF80
extern int g_0000000141DD2398;   // 0x0000000141DD2398
struct ScrambledPtr_140091360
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
static ScrambledPtr_140091360 g_0000000141DEBBA0;   // 0x0000000141DEBBA0
// iblis: differs the same object under the type this unit uses
static int g_0000000141DEBBA8;   // 0x0000000141DEBBA8
static float g_0000000141DEBBB0;   // 0x0000000141DEBBB0
static char g_0000000141DCF25F;   // 0x0000000141DCF25F

char* sub_00000001400BD800();   // 0x00000001400BD800
// iblis: differs this unit uses the type it needs of it
struct ObjectDesc_1400C0520;
struct ObjectOwner_1400C0520;
bool sub_00000001400C0520(const ObjectDesc_1400C0520* pDesc, void* pUnused, ObjectOwner_1400C0520* pOwner);   // 0x00000001400C0520
void sub_0000000140133B10();   // 0x0000000140133B10

// The same steps as the function 0x1400915E0.
// Clears the scrambled pointer and the timer, sets the mode to 7 (0 when the
// feature is off), refreshes the two panels when a pointer was held, then runs the update.
inline void ClearHeld_140091360()
{
    void* pOld = g_0000000141DEBBA0.Exchange(nullptr);
    g_0000000141DEBBB0 = 0.0f;
    if (!g_0000000141DCF25F)
    {
        g_0000000141DEBBA8 = 0;
    }
    else
    {
        g_0000000141DEBBA8 = 7;
        if (pOld)
        {
            char* pState = sub_00000001400BD800();
            if (g_0000000141DCF25F)
                sub_00000001400C0520((const ObjectDesc_1400C0520*)(pState + 0x13F4), nullptr, (ObjectOwner_1400C0520*)(pState + 0xDF40));
        }
    }
    sub_0000000140133B10();
}
struct Row_140091360
{
    char pad00[0x18];
    bool b18;                               // 0x18
    bool b19;                               // 0x19
    char pad1A[6];
};
inline const char* GetPanelName_140091360(const char* szName)
{
    if (!g_0000000141D22448)
        sub_000000014007D670();
    return szName;
}
// 0x0000000140091360
void sub_0000000140091360()
{
{    const unsigned long long nEvent = HashName("UnloadPanel");
    Message_140091360 tMessage(HashName("PanelManager"), nEvent);
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tMessage), GetPanelName_140091360("SkillSelect"), 12);
    tMessage.bOwned = true;
    if (g_0000000141E076A8)
        g_0000000141E076A8->Send(&tMessage);
    tMessage.Free();
    const unsigned long long nEventNext = HashName("UnloadPanel");
    Message_140091360 tMessageNext(HashName("PanelManager"), nEventNext);
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tMessageNext), GetPanelName_140091360("SkillsTreePanel"), 16);
    tMessageNext.bOwned = true;
    if (g_0000000141E076A8)
        g_0000000141E076A8->Send(&tMessageNext);
    tMessageNext.Free();
}
    for (int i = 0; i < 0x29; ++i)
    {
        g_0000000141DEBDF8[i] = 0;
        g_0000000141DEBDB8[i] = 0;
    }
    g_000000014189D814 = 0xFFFF;
    sub_0000000140149A20();
    sub_0000000140149900();
    g_0000000141EDAEA1 = false;
    for (unsigned long long i = 0; i < g_0000000141D25650; ++i)
    {
        static_cast<Row_140091360*>(g_0000000141D25648)[i].b18 = false;
        static_cast<Row_140091360*>(g_0000000141D25648)[i].b19 = false;
    }
    sub_000000014015E570(0);
    sub_0000000140123720(g_PlayerIndex);
    sub_000000014075BF80("Always Run", g_0000000141DD2398);
    ClearHeld_140091360();
}
