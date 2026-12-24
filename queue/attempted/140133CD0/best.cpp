struct sub_000000014009A800_State;

static int g_0000000141DEBBA8;   // 0x0000000141DEBBA8
static int g_0000000141DEBBAC;   // 0x0000000141DEBBAC
static unsigned long long g_0000000141DEBBA0;   // 0x0000000141DEBBA0
static char g_0000000141DCF25F;   // 0x0000000141DCF25F

sub_000000014009A800_State* sub_00000001400BD800(void* pContext);   // 0x00000001400BD800
// iblis: differs this unit uses the type it needs of it
struct ObjectDesc_1400C0520;
struct ObjectOwner_1400C0520;
bool sub_00000001400C0520(const ObjectDesc_1400C0520* pDesc, void* pUnused, ObjectOwner_1400C0520* pOwner);   // 0x00000001400C0520
void sub_0000000140133B10();   // 0x0000000140133B10

// 0x0000000140133CD0
void sub_0000000140133CD0(void* pContext, unsigned long long nValue)
{
    int nOldMode = g_0000000141DEBBA8;
    g_0000000141DEBBAC = (int)(unsigned long long)pContext;
    g_0000000141DEBBA0 = (nValue + 0xD1EB9E970517EE1Dull) ^ 0xE0A9CE9A68C4DDF4ull;
    int nMode = nValue ? 5 : 6;
    g_0000000141DEBBA8 = nMode;
    if (g_0000000141DCF25F && nOldMode != nMode)
    {
        char* pState = (char*)sub_00000001400BD800(pContext);
        if (g_0000000141DCF25F)
            sub_00000001400C0520((const ObjectDesc_1400C0520*)(pState + 0x13F4), nullptr, (ObjectOwner_1400C0520*)(pState + 0xDF40));
    }
    sub_0000000140133B10();
}
