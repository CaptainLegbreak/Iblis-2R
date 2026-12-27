// The Debug build's source for this function (Iblis-2R-Debug 0x140E188D0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
const unsigned int g_dwBitMasks[32] =   // 0x0000000141578EC0
{
    0x00000001, 0x00000002, 0x00000004, 0x00000008, 0x00000010, 0x00000020, 0x00000040, 0x00000080,
    0x00000100, 0x00000200, 0x00000400, 0x00000800, 0x00001000, 0x00002000, 0x00004000, 0x00008000,
    0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000,
    0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000,
};
namespace dbg_1409A5630 {
static __forceinline int sub_00000001409A5630(int nArg1, int nArg2)
{
    return nArg1 * 16 + nArg2;
}

}
namespace dbg_1419F3510 {

static __forceinline int sub_00000001419F3510(unsigned char* pArg1, int nArg2)
{
    return pArg1[nArg2 >> 3] & g_dwBitMasks[nArg2 & 7];
}

}
namespace dbg_1409A5180 {
#define BC_ASSERT(...) ((void)0)
static __forceinline int sub_00000001409A5630(int a0, int a1) { return dbg_1409A5630::sub_00000001409A5630(a0, a1); }
static __forceinline int sub_00000001419F3510(unsigned char* a0, int a1) { return dbg_1419F3510::sub_00000001419F3510((unsigned char*)a0, a1); }

static __forceinline int sub_00000001409A5180(void** hQuestRecord, int nArg2, int nArg3)
{
    D2_ASSERT(hQuestRecord != nullptr);
    void** pLocal1 = hQuestRecord;
    int nLocal2 = sub_00000001409A5630(nArg2, nArg3);
    void* pLocal3 = *pLocal1;
    return sub_00000001419F3510((unsigned char*)pLocal3, nLocal2) ? 1 : 0;
}
#undef BC_ASSERT
}
namespace dbg_140D9F660 {
#define BC_ASSERT(...) ((void)0)
struct D2QuestDataStrc
{
    int nId;                                 // +0x000
    char _unk0x004[0x30C];
    D2QuestDataStrc* pNext;                  // +0x310
};

struct D2QuestInfoStrc
{
    D2QuestDataStrc* pFirst;                 // +0x00
};

struct D2GameStrc
{
    char _unk0x0000[0x21D8];
    D2QuestInfoStrc* pQuestInfo;             // +0x21D8
};

static __forceinline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* ptGame, int nId)
{
    D2QuestInfoStrc* ptInfo = ptGame->pQuestInfo;
    if (nId < 0)
    {
        BC_ASSERT(nId >= 0);
        return 0;
    }
    if (!ptInfo)
        return 0;
    D2QuestDataStrc* ptQuest = ptInfo->pFirst;
    while (ptQuest)
    {
        if (ptQuest->nId == nId)
            return ptQuest;
        ptQuest = ptQuest->pNext;
    }
    return 0;
}
#undef BC_ASSERT
}
namespace dbg_140E0D9A0 {
struct D2GameStrc;
struct Object_140E0D9A0;
struct Object_140E0D9A0
{
    char _unk0x00[0x44];
    int n44;                                // 0x44
    unsigned char n48;                      // 0x48
};
struct D2QuestDataStrc
{
    char _unk0x00[0x20];
    unsigned char n20;                      // 0x20
};

static __forceinline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* a0, int a1) { return (D2QuestDataStrc*)dbg_140D9F660::QUESTS_GetQuestData((dbg_140D9F660::D2GameStrc*)a0, a1); }

static __forceinline int sub_0000000140E0D9A0(D2GameStrc* pArg1)
{
    D2QuestDataStrc* pLocal1 = QUESTS_GetQuestData(pArg1, 35);
    if (pLocal1)
    {
        Object_140E0D9A0* pLocal2 = (Object_140E0D9A0*)(&pLocal1->n20);
        if (pLocal2->n48 && pLocal2->n44 == 0)
            return 1;
    }
    return 0;
}

}
struct Object_140E188D0;
struct Object_140E188D0
{
    char _unk0x00[0x8];
    void* p08;                              // 0x08
    char _unk0x10[0x4];
    unsigned char n14;                      // 0x14
    char _unk0x15[0xA3];
    unsigned char nB8;                      // 0xB8
};

static __forceinline int sub_00000001409A5180(void* a0, int a1, int a2) { return dbg_1409A5180::sub_00000001409A5180((void**)a0, a1, a2); }
static __forceinline int sub_0000000140E0D9A0(void* a0) { return dbg_140E0D9A0::sub_0000000140E0D9A0((dbg_140E0D9A0::D2GameStrc*)a0); }

// 0x0000000140345B20
bool sub_0000000140345B20(Object_140E188D0* pArg1, short nArg2, void* pArg3, void* pArg4)
{
    if (nArg2 >= 537 && nArg2 <= 539 && sub_0000000140E0D9A0(pArg1->p08) && pArg1->n14 == 1 && !pArg1->nB8)
        return true;
    if (sub_00000001409A5180(pArg4, 40, 0))
    {
        switch (nArg2)
        {
        case 511:
            if (!sub_00000001409A5180(pArg4, 40, 4))
                return true;
            break;
        case 520:
            if (!sub_00000001409A5180(pArg4, 40, 10) && !sub_00000001409A5180(pArg4, 40, 5))
                return true;
            break;
        case 513:
            if (!sub_00000001409A5180(pArg4, 40, 6))
                return true;
            break;
        case 521:
            if (!sub_00000001409A5180(pArg4, 40, 7))
                return true;
            break;
        case 515:
            if (!sub_00000001409A5180(pArg4, 40, 8))
                return true;
            break;
        case 512:
            if (!sub_00000001409A5180(pArg4, 40, 9))
                return true;
        }
    }
    return false;
}
