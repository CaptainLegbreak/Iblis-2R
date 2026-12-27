// The Debug build's source for this function (Iblis-2R-Debug 0x1404DA140) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1404D4F60 {
struct Object_1404D62B0;
struct Object_1404D4F60;
struct Object_1404D4F60_1;
struct Object_1404D4F60_2;
struct Object_1404D4F60_3;
struct Object_1404D4F60
{
    char _unk0x00[0xA];
};
#pragma pack(push, 1)
struct Object_1404D4F60_1
{
    int n00;                            // 0x00
    unsigned short n04;                 // 0x04
    int n06;                            // 0x06
};
#pragma pack(pop)
struct Object_1404D4F60_2
{
    char _unk0x00[0xA];
};
#pragma pack(push, 1)
struct Object_1404D4F60_3
{
    int n00;                            // 0x00
    unsigned short n04;                 // 0x04
    int n06;                            // 0x06
};
#pragma pack(pop)

extern char g_00000001418FA580[];   // 0x00000001418FA580
// iblis: differs the debug build's source gives it this type
extern Object_1404D62B0 g_00000001418F87D0[];   // 0x00000001418F87D0
// iblis: differs the debug build's source gives it this type

static __forceinline unsigned short CmdTblGetCmd(int nArg1, int nArg2)
{
    unsigned short nLocal1 = 0xFFFF;
    if (nArg2 == 2 || nArg2 == 3 || nArg2 == 4 || nArg2 == 5)
    {
        int nLocal2 = 0;
        for (; nLocal2 < 138; ++nLocal2)
        {
            Object_1404D4F60_1* pLocal3 = (Object_1404D4F60_1*)((Object_1404D4F60*)g_00000001418F87D0 + nLocal2);
            if (pLocal3->n00 == nArg1 && pLocal3->n06 == nArg2)
            {
                nLocal1 = pLocal3->n04;
                break;
            }
        }
    }
    else
    {
        int nLocal4 = 0;
        for (; nLocal4 < 138; ++nLocal4)
        {
            Object_1404D4F60_3* pLocal5 = (Object_1404D4F60_3*)((Object_1404D4F60_2*)g_00000001418FA580 + nLocal4);
            if (pLocal5->n00 == nArg1 && pLocal5->n06 == nArg2)
            {
                nLocal1 = pLocal5->n04;
                break;
            }
        }
    }
    return (unsigned short)nLocal1;
}

}
namespace dbg_1404D6430 {
static __forceinline int sub_00000001404D6430(unsigned short nArg1)
{
    switch (nArg1)
    {
    case 4096:
        return 16;
    case 8192:
        return 17;
    case 16384:
        return 18;
    }
    return 0xFFFF;
}

}
namespace dbg_1404D6490 {
static __forceinline unsigned short sub_00000001404D6490(unsigned short nArg1)
{
    return nArg1 & 0xF000;
}

}
namespace dbg_1404D5E90 {
static __forceinline int sub_00000001404D6430(unsigned short a0) { return dbg_1404D6430::sub_00000001404D6430((unsigned short)a0); }
static __forceinline unsigned short sub_00000001404D6490(unsigned short a0) { return (unsigned short)dbg_1404D6490::sub_00000001404D6490((unsigned short)a0); }

static __forceinline unsigned short sub_00000001404D5E90(unsigned short nArg1)
{
    return sub_00000001404D6430(sub_00000001404D6490(nArg1));
}

}
namespace dbg_14033DC20 {
static __forceinline long long sub_000000014033DC20(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_140F44550 {
extern void* g_00000001419018F8;   // 0x00000001419018F8
static __forceinline void* sub_000000014033DC20(void* a0) { return (void*)(unsigned long long)dbg_14033DC20::sub_000000014033DC20((char*)a0); }
void* sub_0000000140477C70(unsigned short, void*);   // 0x0000000140477C70
static __forceinline void* Call_sub_0000000140477C70(short a0, void* a1) { return (void*)sub_0000000140477C70((unsigned short)a0, (void*)a1); }

static __forceinline void* sub_0000000140F44550(unsigned short nArg1)
{
    return Call_sub_0000000140477C70(nArg1, sub_000000014033DC20(((char*)&g_00000001419018F8)));
}

}
namespace dbg_1404DA0C0 {
extern char g_0000000141568C30[];   // 0x0000000141568C30
static __forceinline unsigned short CmdTblGetCmd(int a0, int a1) { return (unsigned short)dbg_1404D4F60::CmdTblGetCmd(a0, a1); }
static __forceinline unsigned short sub_00000001404D5E90(unsigned short a0) { return (unsigned short)dbg_1404D5E90::sub_00000001404D5E90((unsigned short)a0); }
static __forceinline void* sub_0000000140F44550(unsigned short a0) { return (void*)dbg_140F44550::sub_0000000140F44550((unsigned short)a0); }

static __forceinline void* sub_00000001404DA0C0(int nArg1, int nArg2)
{
    unsigned short nLocal1 = sub_00000001404D5E90(CmdTblGetCmd(nArg1, nArg2));
    switch (nLocal1)
    {
    case 16:
        return sub_0000000140F44550(0xED2);
    case 17:
        return sub_0000000140F44550(0xED3);
    case 18:
        return sub_0000000140F44550(0xED4);
    }
    return g_0000000141568C30;
}

}
static __forceinline unsigned short CmdTblGetCmd(int a0, int a1) { return (unsigned short)dbg_1404D4F60::CmdTblGetCmd(a0, a1); }
static __forceinline unsigned short sub_00000001404D5E90(unsigned short a0) { return (unsigned short)dbg_1404D5E90::sub_00000001404D5E90((unsigned short)a0); }
static __forceinline void* sub_00000001404DA0C0(int a0, int a1) { return (void*)dbg_1404DA0C0::sub_00000001404DA0C0(a0, a1); }
static __forceinline void* sub_0000000140F44550(unsigned short a0) { return (void*)dbg_140F44550::sub_0000000140F44550((unsigned short)a0); }

// 0x00000001401306E0
void* sub_00000001401306E0(int nArg1, int nArg2)
{
    unsigned short nLocal1 = sub_00000001404D5E90(CmdTblGetCmd(nArg1, nArg2));
    switch (nLocal1)
    {
    case 16:
        return sub_0000000140F44550(0xF2F);
    case 17:
        return sub_0000000140F44550(0xF30);
    }
    return sub_00000001404DA0C0(nArg1, nArg2);
}
