// Text callback of an NPC's talk panel: shows the next message of the NPC, or ends the talk when there is none
// (Iblis-Codex NPCMENU_NpcTextCallback). Clearing the callback has the inlined check that it lives in the game module.
extern "C" unsigned char __cdecl _rotl8(unsigned char nValue, unsigned char nShift);
extern "C" unsigned char __cdecl _rotr8(unsigned char nValue, unsigned char nShift);
#pragma intrinsic(_rotl8, _rotr8)

// The bodies verified for 0x0000000140078480 and 0x0000000140078490, here because the caller was compiled
// knowing which registers they leave alone (LTCG).
// 0x0000000140078480
static __declspec(noinline) void sub_0000000140078480(unsigned char* pByte)
{
    unsigned char n = _rotr8(*pByte, 3);
    n ^= 0xD0;
    n -= 0x45;
    *pByte = _rotr8(n, 2);
}

// 0x0000000140078490
static __declspec(noinline) void sub_0000000140078490(unsigned char* pByte)
{
    unsigned char n = _rotl8(*pByte, 2);
    n += 0x45;
    n ^= 0xD0;
    *pByte = _rotl8(n, 3);
}

struct Unit;
struct Guard_140138250
{
    unsigned char pad00[0x11];
    unsigned char nExpected;                // 0x11
};

static const unsigned char g_0000000141717CE8[16] = { 0x0F, 0x05, 0x03, 0x07, 0x0A, 0x01, 0x06, 0x0B, 0x04, 0x02, 0x0E, 0x0C, 0x00, 0x0D, 0x09, 0x08 };
extern Guard_140138250* g_0000000141D68208;   // 0x0000000141D68208

typedef void (*Callback_1401735E0)();
extern Callback_1401735E0 g_0000000141ED9E18;   // 0x0000000141ED9E18
extern bool g_0000000141EDAEA0;   // 0x0000000141EDAEA0
extern int g_0000000141EDAEA4;   // 0x0000000141EDAEA4
extern unsigned short g_0000000141EDAEA8;   // 0x0000000141EDAEA8
extern unsigned short g_0000000141EDAEAA;   // 0x0000000141EDAEAA
extern unsigned short g_0000000141EDAEAC;   // 0x0000000141EDAEAC
extern int g_0000000141EDAF5C;   // 0x0000000141EDAF5C
extern unsigned short g_0000000141EDAF64;   // 0x0000000141EDAF64

// The ids of the messages already shown.
struct IdStack_1401767A0
{
    unsigned short aIds[10];                // 0x00
    unsigned short nCount;                  // 0x14

    void Push(const unsigned short& nId)
    {
        if (nCount < 9)
        {
            aIds[nCount] = nId;
            ++nCount;
        }
    }
};
extern IdStack_1401767A0 g_0000000141EDAFF0;   // 0x0000000141EDAFF0

struct NpcEntry_140172D20
{
    short nClassId;                         // 0x00
    char _unk0x02[0x40 - 0x02];
    bool bEnabled;                          // 0x40
    char _unk0x41[0x48 - 0x41];
};
extern void* g_0000000141E14898;   // 0x0000000141E14898
extern unsigned long long g_0000000141E148A0;   // 0x0000000141E148A0

void sub_000000014010F530(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x000000014010F530
// non-original: noalias stands for what the link knew, that this function writes none of the globals here
__declspec(noalias) unsigned short sub_0000000140172A40(unsigned short nId);   // 0x0000000140172A40
void* sub_0000000140172100();   // 0x0000000140172100
bool sub_0000000140172CB0(unsigned short nId);   // 0x0000000140172CB0
void sub_0000000140138340(void* pPanel, unsigned short nId, Callback_1401735E0 pfnCallback);   // 0x0000000140138340
void sub_0000000140138250(Callback_1401735E0 pfnCallback);   // 0x0000000140138250
void sub_000000014014AE80(int nId, int nMode, unsigned short nValue);   // 0x000000014014AE80
void sub_0000000140177AA0(void* pNpc, int nMode);   // 0x0000000140177AA0
void sub_000000014017FEB0(int nId);   // 0x000000014017FEB0
void sub_00000001400A1070(int nPanel, int nMode);   // 0x00000001400A1070
void sub_0000000140177300();   // 0x0000000140177300

__forceinline unsigned char Decode_140138250(unsigned char n)
{
    unsigned char d = (unsigned char)((g_0000000141717CE8[n >> 4] << 4) | g_0000000141717CE8[n & 0xF]);
    d ^= 0xCE;
    return _rotl8((unsigned char)(_rotr8(d, 3) ^ 0xC7), 3);
}

__forceinline void ClearCallback_140172D20(unsigned char nGuard)
{
    Callback_1401735E0 pfnCallback = nullptr;
    g_0000000141ED9E18 = pfnCallback;
    nGuard = 0xEE;   // 0x69 encoded
    sub_0000000140078480(&nGuard);
    *(volatile unsigned char*)&nGuard = nGuard;
    sub_0000000140078490(&nGuard);
    if (Decode_140138250(nGuard) == g_0000000141D68208->nExpected)
        *(volatile unsigned char*)pfnCallback;
}


// The number of NPC entries.
inline unsigned long long GetNpcCount()
{
    // non-original: the arms are the same value; the image reads the count whole and then compares its low half.
    if (g_0000000141E148A0)
        return g_0000000141E148A0;
    return 0;
}

inline int NPCMENU_FindNpcIndex(void* pNpc)
{
    if (!pNpc)
        return -1;
    const int nClassId = *reinterpret_cast<int*>(static_cast<char*>(pNpc) + 4);
    const unsigned long long nCount = GetNpcCount();
    for (int i = 0; i < static_cast<int>(nCount); ++i)
    {
        if (static_cast<NpcEntry_140172D20*>(g_0000000141E14898)[i].nClassId == static_cast<short>(nClassId))
            return i;
    }
    return 0;
}

// 0x0000000140172D20
bool sub_0000000140172D20(void* pContext, int nArg, int nValue)
{
    g_0000000141EDAEAA = sub_0000000140172A40(g_0000000141EDAEA8);
    if (g_0000000141EDAEA8 == 0x251)
        sub_000000014010F530(0xF1, nullptr, nullptr, nullptr, false);
    if (g_0000000141EDAEA8 == 0x21A)
        sub_000000014010F530(0xED, nullptr, nullptr, nullptr, false);

    if (g_0000000141EDAEA0 == true)
    {
        if (g_0000000141EDAEAA != 0xFFFF && sub_0000000140172100())
        {
            const unsigned short nId = g_0000000141EDAEAA;
            g_0000000141EDAEAC = nId;
            void* const pNpc = sub_0000000140172100();
            sub_0000000140138340(pNpc, nId, (Callback_1401735E0)&sub_0000000140172D20);
            g_0000000141EDAFF0.Push(g_0000000141EDAEAC);
            sub_0000000140138250((Callback_1401735E0)&sub_0000000140172D20);
            g_0000000141EDAEA8 = g_0000000141EDAEAC;
            sub_000000014014AE80(g_0000000141EDAF5C, 1, g_0000000141EDAEAC);
            g_0000000141EDAEAA = sub_0000000140172A40(g_0000000141EDAEAC);
            return true;
        }

        g_0000000141EDAEA0 = false;
        ClearCallback_140172D20(0);
        const int nIndex = NPCMENU_FindNpcIndex(sub_0000000140172100());
        if ((!nArg || !nValue) && !sub_0000000140172CB0(g_0000000141EDAF64) && nIndex >= 0 && sub_0000000140172100()
            && nIndex < static_cast<int>(g_0000000141E148A0) && static_cast<NpcEntry_140172D20*>(g_0000000141E14898)[nIndex].bEnabled)
        {
            g_0000000141EDAEA4 = 1;
            if (sub_0000000140172100())
            {
                sub_0000000140177AA0(sub_0000000140172100(), 1);
                return true;
            }
        }

        g_0000000141EDAEA4 = 0;
        sub_000000014017FEB0(g_0000000141EDAF5C);
        sub_00000001400A1070(8, 0);
        return false;
    }

    g_0000000141EDAEA0 = false;
    ClearCallback_140172D20(0);
    g_0000000141EDAEA8 = 0xFFFF;
    sub_0000000140177300();
    return false;
}
