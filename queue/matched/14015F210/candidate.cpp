struct sub_00000001400AB570_State;

static int g_00000001419E95C0;   // 0x00000001419E95C0
static int g_00000001419E95C4;   // 0x00000001419E95C4
static unsigned long long g_00000001419E95B8;   // 0x00000001419E95B8
static char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

sub_00000001400AB570_State* sub_00000001400D4F90(void* pContext);   // 0x00000001400D4F90
// iblis: differs this unit uses the type it needs of it
struct ObjectDesc_1400D7D30;
struct ObjectOwner_1400D7D30;
bool sub_00000001400D7D30(const ObjectDesc_1400D7D30* pDesc, void* pUnused, ObjectOwner_1400D7D30* pOwner);   // 0x00000001400D7D30
void sub_000000014015EF90();   // 0x000000014015EF90

// 0x000000014015F210
void sub_000000014015F210(void* pContext, unsigned long long nValue)
{
    int nOldMode = g_00000001419E95C0;
    g_00000001419E95C4 = (int)(unsigned long long)pContext;
    g_00000001419E95B8 = (nValue + 0xD1EB9E970517EE1Dull) ^ 0xE0A9CE9A68C4DDF4ull;
    int nMode = nValue ? 5 : 6;
    g_00000001419E95C0 = nMode;
    if (g_0000000141EBE4B7 && nOldMode != nMode)
    {
        char* pState = (char*)sub_00000001400D4F90(pContext);
        if (g_0000000141EBE4B7)
            sub_00000001400D7D30((const ObjectDesc_1400D7D30*)(pState + 0x13F4), nullptr, (ObjectOwner_1400D7D30*)(pState + 0xDF40));
    }
    sub_000000014015EF90();
}
