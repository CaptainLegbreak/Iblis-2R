struct ScrambledPtr_140166540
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
static ScrambledPtr_140166540 g_0000000141DEBBA0;   // 0x0000000141DEBBA0
// iblis: differs the same object under the type this unit uses
static int g_0000000141DEBBA8;   // 0x0000000141DEBBA8
static float g_0000000141DEBBB0;   // 0x0000000141DEBBB0
static char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern int g_0000000141DEBE64;   // 0x0000000141DEBE64
extern int g_0000000141DEBE6C;   // 0x0000000141DEBE6C

char* sub_00000001400BD800();   // 0x00000001400BD800
// iblis: differs this unit uses the type it needs of it
struct ObjectDesc_1400C0520;
struct ObjectOwner_1400C0520;
bool sub_00000001400C0520(const ObjectDesc_1400C0520* pDesc, void* pUnused, ObjectOwner_1400C0520* pOwner);   // 0x00000001400C0520
void sub_0000000140133B10();   // 0x0000000140133B10
void sub_0000000140133D30(void* pNew);   // 0x0000000140133D30
void sub_00000001400F0180(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
struct sub_0000000140226610_Target { char unk0x00[8]; int nId; };
int sub_00000001400AC000(sub_0000000140226610_Target* pTarget);   // 0x00000001400AC000
bool sub_0000000140166450(sub_0000000140226610_Target* pTarget);   // 0x0000000140166450

// Toggles the target's panel: when it may open, opens it (state 1 to 2: remembers the target id, clears the held
// panel and plays the target's sound) or closes it (state 2 to 1: shows the target and plays sound 1); when it may
// not, plays sound 3.
// 0x0000000140166540
bool sub_0000000140166540(sub_0000000140226610_Target* pTarget)
{
    bool bAllowed = sub_0000000140166450(pTarget);
    if (bAllowed)
    {
        if (g_0000000141DEBE64 == 1)
        {
            g_0000000141DEBE64 = 2;
            int nId = -1;
            if (pTarget)
                nId = pTarget->nId;
            g_0000000141DEBE6C = nId;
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
            sub_00000001400F0180(sub_00000001400AC000(pTarget), nullptr, nullptr, nullptr, false);
        }
        else if (g_0000000141DEBE64 == 2)
        {
            g_0000000141DEBE64 = 1;
            g_0000000141DEBE6C = 0;
            sub_0000000140133D30(pTarget);
            sub_00000001400F0180(1, nullptr, nullptr, nullptr, false);
        }
    }
    else if (pTarget)
    {
        sub_00000001400F0180(3, nullptr, nullptr, nullptr, false);
    }
    return bAllowed;
}
