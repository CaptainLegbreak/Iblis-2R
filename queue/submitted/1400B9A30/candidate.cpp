// The Debug build's source for this function (Iblis-2R-Debug 0x140615D00) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
namespace dbg_140B18B40 {
struct UNIT;
struct D2AnimSeqTxt;

struct D2AnimSeqRecordStrc
{
    const D2AnimSeqTxt* pAnimSeqTxtRecord;
};

struct Info_1402387A0;
struct Object_1402387A0;
Info_1402387A0* sub_000000014028B420(Object_1402387A0*);   // 0x000000014028B420
static __forceinline const D2AnimSeqRecordStrc* Call_sub_000000014028B420(const UNIT* a0) { return (const D2AnimSeqRecordStrc*)sub_000000014028B420((Object_1402387A0*)a0); }

static __forceinline const D2AnimSeqTxt* DATATBLS_GetMonSeqTxtRecordFromUnit(const UNIT* pUnit)
{
    const D2AnimSeqRecordStrc* pRecord = Call_sub_000000014028B420(pUnit);
    if (!pRecord)
        return nullptr;
    return pRecord->pAnimSeqTxtRecord;
}

}
namespace dbg_140B18B80 {
struct UNIT;
struct D2AnimSeqTxt;

struct D2AnimSeqRecordStrc
{
    const D2AnimSeqTxt* pAnimSeqTxtRecord;
    unsigned int nSeqFramesCount;
};

struct Info_1402387A0;
struct Object_1402387A0;
Info_1402387A0* sub_000000014028B420(Object_1402387A0*);   // 0x000000014028B420
static __forceinline const D2AnimSeqRecordStrc* Call_sub_000000014028B420(const UNIT* a0) { return (const D2AnimSeqRecordStrc*)sub_000000014028B420((Object_1402387A0*)a0); }

static __forceinline unsigned int DATATBLS_GetSeqFramePointsCount(const UNIT* pUnit)
{
    const D2AnimSeqRecordStrc* pRecord = Call_sub_000000014028B420(pUnit);
    if (!pRecord)
        return 0;
    return pRecord->nSeqFramesCount << 8;
}

}
namespace dbg_140B18C50 {
#define BC_ASSERT(...) ((void)0)
struct Object_140B18C50;
struct Object_140B18C50
{
    char _unk0x00[0x2];
    unsigned char n02;                      // 0x02
    unsigned char n03;                      // 0x03
    unsigned char n04;                      // 0x04
    unsigned char n05;                      // 0x05
};

static __forceinline void sub_0000000140B18C50(Object_140B18C50* pArg1, int nArg2, int nArg3, int* pArg4, int* pArg5, int* pArg6, int* pArg7)
{
    if (!pArg1)
    {
        *pArg4 = 0;
        *pArg5 = 0;
        *pArg6 = 0;
        *pArg7 = 0;
        return;
    }
    Object_140B18C50* pLocal1 = pArg1;
    int nLocal2 = nArg2 >> 8;
    int nLocal3 = nArg3 >> 8;
    Object_140B18C50* ptSeq = &pLocal1[nLocal2];
    D2_ASSERT(ptSeq);
    *pArg4 = ptSeq->n02;
    *pArg5 = ptSeq->n03;
    *pArg6 = ptSeq->n04;
    if (nArg2 == nArg3)
    {
        *pArg7 = ptSeq->n05;
        return;
    }
    *pArg7 = 0;
    int nLocal4 = nLocal3 + 1;
    ptSeq = &pLocal1[nLocal4];
    for (; nLocal4 <= nLocal2; ++nLocal4)
    {
        if (ptSeq->n05)
            *pArg7 = ptSeq->n05;
        ++ptSeq;
    }
}
#undef BC_ASSERT
}
struct D2AnimSeqTxt;
struct UNIT;
struct UNIT
{
    char _unk0x00[0xC];
    int dwAnimMode;                         // 0x0C
};

int sub_00000001400CB3B0(void*, int);   // 0x00000001400CB3B0
// iblis: differs the debug build's source gives it this prototype
static __forceinline D2AnimSeqTxt const* DATATBLS_GetMonSeqTxtRecordFromUnit(UNIT const* a0) { return (D2AnimSeqTxt const*)dbg_140B18B40::DATATBLS_GetMonSeqTxtRecordFromUnit((const dbg_140B18B40::UNIT*)a0); }
static __forceinline unsigned int DATATBLS_GetSeqFramePointsCount(UNIT const* a0) { return (unsigned int)dbg_140B18B80::DATATBLS_GetSeqFramePointsCount((const dbg_140B18B80::UNIT*)a0); }
static __forceinline void sub_0000000140B18C50(void* a0, int a1, int a2, void* a3, void* a4, void* a5, void* a6) { dbg_140B18C50::sub_0000000140B18C50((dbg_140B18C50::Object_140B18C50*)a0, a1, a2, (int*)a3, (int*)a4, (int*)a5, (int*)a6); }

// 0x00000001400B9A30
void sub_00000001400B9A30(UNIT* pArg1)
{
    UNIT* pLocal1 = pArg1;
    D2AnimSeqTxt* pLocal2 = (D2AnimSeqTxt*)DATATBLS_GetMonSeqTxtRecordFromUnit((UNIT const*)pArg1);
    int nLocal3 = (int)DATATBLS_GetSeqFramePointsCount((UNIT const*)pArg1) >> 8;
    for (int nLocal4 = 0; nLocal4 < nLocal3; ++nLocal4)
    {
        int nLocal5;
        int nLocal6;
        int nLocal7;
        int nLocal8;
        sub_0000000140B18C50(pLocal2, nLocal4 << 8, nLocal4 << 8, &nLocal8, &nLocal5, &nLocal6, &nLocal7);
        pLocal1->dwAnimMode = nLocal8;
        sub_00000001400CB3B0(pArg1, 0);   // the callee never reads the second value; what was passed is not known
    }
}
