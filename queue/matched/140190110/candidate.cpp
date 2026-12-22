struct Unit;
Unit* sub_0000000140073B10(int);   // 0x0000000140073B10
static int g_PlayerIndex;   // 0x0000000141EBE5EC

struct Session_140190110
{
    int nMagic;                     // 0x00, 0x01020304 while valid
    char unk0x04[0x3C];
    void* p40;                      // 0x40
};
Session_140190110* sub_000000014027D6D0(Unit* pUnit);   // 0x000000014027D6D0
// iblis: differs this unit uses the type it needs of it

// A pointer kept xor-and-offset scrambled in memory.
struct ScrambledPtr_140190110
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
static ScrambledPtr_140190110 g_00000001419E95B8;   // 0x00000001419E95B8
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

// Unless the player's session is live, clears the scrambled pointer and the timer, sets the mode to 7 (0 when the
// feature is off), refreshes the two panels when a pointer was held, then runs the update.
// 0x0000000140190110
void sub_0000000140190110()
{
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    if (pPlayer)
    {
        Session_140190110* pSession = sub_000000014027D6D0(pPlayer);
        if (pSession && pSession->nMagic == 0x1020304 && pSession->p40)
            return;
    }

    void* pOld = g_00000001419E95B8.Exchange(nullptr);
    g_00000001419E95C8 = 0.0f;
    if (g_0000000141EBE4B7)
    {
        g_00000001419E95C0 = 7;
        if (pOld)
        {
            char* pState = sub_00000001400D4F90();
            if (g_0000000141EBE4B7)
                sub_00000001400D7D30((const ObjectDesc_1400D7D30*)(pState + 0x13F4), nullptr, (ObjectOwner_1400D7D30*)(pState + 0xDF40));
        }
    }
    else
    {
        g_00000001419E95C0 = 0;
    }
    sub_000000014015EF90();
}
