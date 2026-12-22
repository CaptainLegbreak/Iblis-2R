struct ScrambledPtr_1401A3C90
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
static ScrambledPtr_1401A3C90 g_00000001419E95B8;   // 0x00000001419E95B8
// iblis: differs the same object under the type this unit uses
static int g_00000001419E95C0;   // 0x00000001419E95C0
static float g_00000001419E95C8;   // 0x00000001419E95C8
static char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern int g_0000000141EDB0CC;   // 0x0000000141EDB0CC
extern int g_0000000141EDB0D4;   // 0x0000000141EDB0D4

char* sub_00000001400D4F90();   // 0x00000001400D4F90
// iblis: differs this unit uses the type it needs of it
struct ObjectDesc_1400D7D30;
struct ObjectOwner_1400D7D30;
bool sub_00000001400D7D30(const ObjectDesc_1400D7D30* pDesc, void* pUnused, ObjectOwner_1400D7D30* pOwner);   // 0x00000001400D7D30
void sub_000000014015EF90();   // 0x000000014015EF90
void sub_000000014015F290(void* pNew);   // 0x000000014015F290
void sub_000000014010F530(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x000000014010F530
struct sub_0000000140226610_Target { char unk0x00[8]; int nId; };
int sub_00000001400C34C0(sub_0000000140226610_Target* pTarget);   // 0x00000001400C34C0
bool sub_00000001401A3BA0(sub_0000000140226610_Target* pTarget);   // 0x00000001401A3BA0

// Toggles the target's panel: when it may open, opens it (state 1 to 2: remembers the target id, clears the held
// panel and plays the target's sound) or closes it (state 2 to 1: shows the target and plays sound 1); when it may
// not, plays sound 3.
// 0x00000001401A3C90
bool sub_00000001401A3C90(sub_0000000140226610_Target* pTarget)
{
    bool bAllowed = sub_00000001401A3BA0(pTarget);
    if (bAllowed)
    {
        if (g_0000000141EDB0CC == 1)
        {
            g_0000000141EDB0CC = 2;
            int nId = -1;
            if (pTarget)
                nId = pTarget->nId;
            g_0000000141EDB0D4 = nId;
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
            sub_000000014010F530(sub_00000001400C34C0(pTarget), nullptr, nullptr, nullptr, false);
        }
        else if (g_0000000141EDB0CC == 2)
        {
            g_0000000141EDB0CC = 1;
            g_0000000141EDB0D4 = 0;
            sub_000000014015F290(pTarget);
            sub_000000014010F530(1, nullptr, nullptr, nullptr, false);
        }
    }
    else if (pTarget)
    {
        sub_000000014010F530(3, nullptr, nullptr, nullptr, false);
    }
    return bAllowed;
}
