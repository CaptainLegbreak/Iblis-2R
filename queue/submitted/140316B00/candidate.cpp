// The Debug build's source for this function (Iblis-2R-Debug 0x140D78A80) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_140485AA0 {
struct Object_140485AA0;
struct Object_140485AA0
{
    long long n00;                          // 0x00
    long long n08;                          // 0x08
};

static __forceinline void* sub_0000000140485AA0(Object_140485AA0* pArg1, long long nArg2, long long nArg3)
{
    pArg1->n00 = nArg2;
    pArg1->n08 = pArg1->n00 + nArg3;
    return pArg1;
}

}
namespace dbg_140FC3E80 {
struct D2ClientGlobalsStrc
{
    char _unk0x00[0x08];
};

extern D2ClientGlobalsStrc g_000000014A89FE30;   // 0x0000000141915830
// iblis: differs the debug build's source gives it this type

static __forceinline D2ClientGlobalsStrc* GetGlobalInitParams()
{
    return &g_000000014A89FE30;
}

}
namespace dbg_140C7DA10 {
struct Object_140485AA0;
struct Object_140C7DA10;
struct Object_140C7DA10_1;
struct Object_140C7DA10_2;
struct Object_140C7DA10_3;
struct Object_140C7DA10
{
    char _unk0x00[0x28];
    void* p28;                          // 0x28
};
struct Object_140C7DA10_1
{
    Object_140C7DA10* p00;              // 0x00
};
struct Object_140C7DA10_2
{
    void* _unk0x00[2];
};
struct Object_140C7DA10_3
{
    int n00;                            // 0x00
};

static __forceinline void* sub_0000000140485AA0(Object_140485AA0* a0, long long a1, long long a2) { return (void*)dbg_140485AA0::sub_0000000140485AA0((dbg_140485AA0::Object_140485AA0*)a0, (long long)a1, (long long)a2); }
static __forceinline void* sub_0000000140FC3E80() { return (void*)dbg_140FC3E80::GetGlobalInitParams(); }

static __forceinline void sub_0000000140C7DA10(Object_140C7DA10_3* pArg1, long long nArg2, long long nArg3)
{
    Object_140C7DA10_1* pLocal1 = (Object_140C7DA10_1*)sub_0000000140FC3E80();

    Object_140C7DA10_2 tLocal4;
    void* pLocal3 = sub_0000000140485AA0((Object_140485AA0*)(&tLocal4), nArg2, nArg3);
    int nLocal5 = pArg1->n00;
    ((void (*)(void*, int, void*))(pLocal1->p00->p28))(pLocal1, nLocal5, pLocal3);
}

}
namespace dbg_140C7DA80 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_140C7DA10_3;

struct Target_140313930;
void sub_00000001403147B0(Target_140313930*);   // 0x00000001403147B0
static __forceinline void Call_sub_00000001403147B0(void* a0) { sub_00000001403147B0((Target_140313930*)a0); }
static __forceinline void sub_0000000140C7DA10(Object_140C7DA10_3* a0, long long a1, long long a2) { dbg_140C7DA10::sub_0000000140C7DA10((dbg_140C7DA10::Object_140C7DA10_3*)a0, (long long)a1, (long long)a2); }

static __forceinline void D2GAME_PACKETS_SendPacket(void* pArg1, long long nArg2, long long nArg3)
{
    void* ptClient = pArg1;
    BC_ASSERT_TEXT(ptClient, "ptClient != nullptr");
    if (!ptClient)
    {
        return;
    }
    Call_sub_00000001403147B0(ptClient);
    sub_0000000140C7DA10((Object_140C7DA10_3*)ptClient, nArg2, nArg3);
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140C779D0 {
struct D2ClientStrc;
struct Object_140C779D0;
#pragma pack(push, 1)
struct Object_140C779D0
{
    unsigned char n00;                  // 0x00
    unsigned char n01;                  // 0x01
    unsigned char n02;                  // 0x02
    unsigned short n03;                 // 0x03
    int n05;                            // 0x05
    int n09;                            // 0x09
    char _unk0x0D[0x3];
};
#pragma pack(pop)

static __forceinline void D2GAME_PACKETS_SendPacket(D2ClientStrc* a0, void const* a1, int a2) { dbg_140C7DA80::D2GAME_PACKETS_SendPacket((void*)a0, (long long)(unsigned long long)a1, (long long)a2); }
extern "C" void* memset(void*, int, unsigned long long);

static __forceinline void sub_0000000140C779D0(void* pArg1, unsigned char nArg2, int nArg3, int nArg4, int nArg5, unsigned short nArg6)
{
    Object_140C779D0 tLocal1;
    memset(&tLocal1, 0, 13);
    tLocal1.n00 = 122;
    tLocal1.n01 = nArg2;
    tLocal1.n02 = *(unsigned char*)&nArg3;
    tLocal1.n03 = nArg6;
    tLocal1.n09 = nArg4;
    tLocal1.n05 = nArg5;
    D2GAME_PACKETS_SendPacket((D2ClientStrc*)pArg1, &tLocal1, 13);
}

}
namespace dbg_1409F3CD0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    int dwUnitType;                          // +0x00
};

static __forceinline int UnitGetType(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 6;
    return hUnit->dwUnitType;
}
#undef BC_ASSERT
}
namespace dbg_1409F37A0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2PlayerDataStrc;
enum D2UnitType { UNIT_PLAYER = 0 };
struct UNIT
{
    D2UnitType dwUnitType;
    unsigned char padding[0x10 - sizeof(int)];
    D2PlayerDataStrc* pMonsterData;
};
static __forceinline D2PlayerDataStrc* UnitGetPlayerInfo(UNIT* ptUnit)
{
    UNIT* pUnit = ptUnit;
    BC_ASSERT_TEXT(pUnit, "ptUnit");
    BC_ASSERT_TEXT(pUnit->dwUnitType == UNIT_PLAYER, "ptUnit->eType == UNIT_PLAYER");
    return pUnit->pMonsterData;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140C99910 {
struct UNIT;
struct D2ClientStrc;

struct D2PlayerDataStrc
{
    char _unk0x00[0xF0];
    D2ClientStrc* pClient;                           // +0xF0
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline D2PlayerDataStrc* UnitGetPlayerInfo(UNIT* a0) { return (D2PlayerDataStrc*)dbg_1409F37A0::UnitGetPlayerInfo((dbg_1409F37A0::UNIT*)a0); }

static __forceinline D2ClientStrc* UnitGetClient(UNIT* pPlayer)
{
    if (!pPlayer || UnitGetType(pPlayer) != 0)
        return nullptr;
    D2PlayerDataStrc* pData = UnitGetPlayerInfo(pPlayer);
    return pData->pClient;
}

}
struct D2ClientStrc;
struct UNIT;
struct Object_140D78A80;
struct Object_140D78A80
{
    int n00;                            // 0x00
    int n04;                            // 0x04
    unsigned short n08;                 // 0x08
    char _unk0x0A[0x2];
    int n0C;                            // 0x0C
};

static __forceinline void sub_0000000140C779D0(void* a0, unsigned char a1, int a2, int a3, int a4, unsigned short a5) { dbg_140C779D0::sub_0000000140C779D0((void*)a0, (unsigned char)a1, a2, a3, a4, (unsigned short)a5); }
static __forceinline D2ClientStrc* UnitGetClient(UNIT* a0) { return (D2ClientStrc*)dbg_140C99910::UnitGetClient((dbg_140C99910::UNIT*)a0); }

// 0x0000000140316B00
void sub_0000000140316B00(void* pArg1, void* pArg2, void* pArg3)
{
    Object_140D78A80* pLocal1 = (Object_140D78A80*)pArg3;
    unsigned short nLocal2 = pLocal1->n08;
    int nLocal3 = pLocal1->n04;
    int nLocal4 = pLocal1->n00;
    int nLocal5 = pLocal1->n0C;
    void* pLocal6 = UnitGetClient((UNIT*)pArg2);
    sub_0000000140C779D0(pLocal6, 0, nLocal5, nLocal4, nLocal3, nLocal2);
}
