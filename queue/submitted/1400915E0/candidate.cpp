struct Unit;
Unit* sub_000000014006B290(int);   // 0x000000014006B290
static int g_PlayerIndex;   // 0x0000000141DD2314

struct Session_1400915E0
{
    char unk0x04[0x3C];
    void* p40;                      // 0x40
};
Session_1400915E0* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970
// iblis: differs this unit uses the type it needs of it

// The object the input belongs to, with the number it is stored as.
struct PointerSlot_1400915E0
{
    unsigned long long nValue;


    void* Exchange(void* pNew)
    {
        unsigned long long nOld = nValue;
        nValue = (reinterpret_cast<unsigned long long>(pNew));
        return reinterpret_cast<void*>((nOld));
    }
};
static PointerSlot_1400915E0 g_0000000141DEBBA0;   // 0x0000000141DEBBA0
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

// Clears the pointer and the timer, sets the mode to 7 (0 when the
// feature is off), refreshes the two panels when a pointer was held, then runs the update.
// 0x00000001400915E0
void sub_00000001400915E0()
{
    void* pOld = g_0000000141DEBBA0.Exchange(nullptr);
    g_0000000141DEBBB0 = 0.0f;
    if (g_0000000141DCF25F)
    {
        g_0000000141DEBBA8 = 7;
        if (pOld)
        {
            char* pState = sub_00000001400BD800();
            if (g_0000000141DCF25F)
                sub_00000001400C0520((const ObjectDesc_1400C0520*)(pState + 0x13F4), nullptr, (ObjectOwner_1400C0520*)(pState + 0xDF40));
        }
    }
    else
    {
        g_0000000141DEBBA8 = 0;
    }
    sub_0000000140133B10();
}
