// The Debug build's source for this function (Iblis-2R-Debug 0x140B85B80) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_140B859A0 {
struct Object_140B859A0;
struct Object_140B859A0_1;
struct Object_140B859A0_2;
struct Object_140B859A0_2
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    char _unk0x08[0x4];
    int n0C;                                // 0x0C
};
struct Object_140B859A0_1
{
    int n00;                                // 0x00
    int n04;                                // 0x04
};
struct Object_140B859A0
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    char _unk0x08[0x4];
    int n0C;                                // 0x0C
    Object_140B859A0_1* p10;                // 0x10
};

static __forceinline unsigned char sub_0000000140B859A0(Object_140B859A0_2* pArg1, Object_140B859A0* pArg2)
{
    if (pArg2->n00 < pArg2->p10->n00 && pArg1->n04 > pArg2->n04 && !(pArg2->n0C & 1) && !(pArg1->n0C & 1))
        return 1;
    if (pArg2->n04 > pArg2->p10->n04 && pArg1->n00 > pArg2->n00 && !(pArg2->n0C & 1) && !(pArg1->n0C & 1))
        return 1;
    return 0;
}

}
namespace dbg_140B85A50 {
struct Object_140B85A50;
struct Object_140B85A50_1;
struct Object_140B85A50_2;
struct Object_140B85A50_2
{
    int n00;                                // 0x00
    int n04;                                // 0x04
};
struct Object_140B85A50_1
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    char _unk0x08[0x4];
    int n0C;                                // 0x0C
    Object_140B85A50* p10;                  // 0x10
};
struct Object_140B85A50
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    char _unk0x08[0x4];
    int n0C;                                // 0x0C
    Object_140B85A50_2* p10;                // 0x10
};

static __forceinline unsigned char sub_0000000140B85A50(Object_140B85A50_1* pArg1)
{
    Object_140B85A50* pLocal1 = pArg1->p10;
    if (pArg1->n00 < pArg1->p10->n00 && pLocal1->n04 < pLocal1->p10->n04 && !(pArg1->n0C & 1) && !(pLocal1->n0C & 1))
        return 1;
    if (pArg1->n04 > pArg1->p10->n04 && pLocal1->n00 < pLocal1->p10->n00 && !(pArg1->n0C & 1) && !(pLocal1->n0C & 1))
        return 1;
    return 0;
}

}
namespace dbg_140B85B10 {
struct Object_140B85B10;
struct Object_140B85B10_1;
struct Object_140B85B10
{
    int n00;                            // 0x00
    int n04;                            // 0x04
    char _unk0x08[0x4];
    int n0C;                            // 0x0C
    void* p10;                          // 0x10
};
struct Object_140B85B10_1
{
    int n00;                            // 0x00
    int n04;                            // 0x04
    char _unk0x08[0x4];
    int n0C;                            // 0x0C
};

static __forceinline bool sub_0000000140B85B10(Object_140B85B10* pArg1)
{
    Object_140B85B10_1* pLocal1 = (Object_140B85B10_1*)pArg1->p10;
    if (pArg1->n04 < pLocal1->n04)
    {
        return true;
    }
    if (pArg1->n00 > pLocal1->n00)
    {
        return true;
    }
    if (pArg1->n0C & 1)
    {
        return true;
    }
    if (pLocal1->n0C & 1)
    {
        return true;
    }
    return false;
}

}
struct Object_140B85A50_1;
struct Object_140B85B80;
struct Object_140B85B80_1;
struct Object_140B85B80_1
{
    char _unk0x00[0x18];
    Object_140B85B80* p18;                  // 0x18
};
struct Object_140B85B80
{
    int n00;                                // 0x00
    char _unk0x04[0xB4];
    Object_140B85A50_1* pB8;                // 0xB8
};
struct Object_140B85A50_1
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
    char _unk0x09[0x7];
    Object_140B85A50_1* p10;                // 0x10
};

static __forceinline bool sub_0000000140B859A0(void* a0, void* a1) { return (bool)dbg_140B859A0::sub_0000000140B859A0((dbg_140B859A0::Object_140B859A0_2*)a0, (dbg_140B859A0::Object_140B859A0*)a1); }
static __forceinline unsigned char sub_0000000140B85A50(Object_140B85A50_1* a0) { return (unsigned char)dbg_140B85A50::sub_0000000140B85A50((dbg_140B85A50::Object_140B85A50_1*)a0); }
static __forceinline bool sub_0000000140B85B10(void* a0) { return dbg_140B85B10::sub_0000000140B85B10((dbg_140B85B10::Object_140B85B10*)a0); }

// 0x00000001402BBED0
void sub_00000001402BBED0(Object_140B85B80_1* pArg1)
{
    Object_140B85B80* pLocal1 = pArg1->p18;
    Object_140B85A50_1* pLocal2 = pLocal1->pB8;
    Object_140B85A50_1* pLocal3 = pLocal2;
    int nLocal4 = 0;
    while (pLocal3->p10 != pLocal2)
    {
        pLocal3 = pLocal3->p10;
    }
    do
    {
        if (sub_0000000140B859A0(pLocal3, pLocal2))
        {
            Object_140B85A50_1* pLocal5 = pLocal2;
            Object_140B85A50_1* pLocal6 = nullptr;
            do
            {
                if (pLocal2 == pLocal1->pB8)
                    nLocal4 = 1;
                if (sub_0000000140B85B10(pLocal2))
                    break;
                if (sub_0000000140B85A50(pLocal2))
                    pLocal6 = pLocal2;
                pLocal3 = pLocal2;
                pLocal2 = pLocal2->p10;
            } while (pLocal2 != pLocal5);
            if (pLocal6)
            {
                Object_140B85A50_1* pLocal7 = pLocal5;
                while (pLocal7 != pLocal6)
                {
                    pLocal7->n08 = 1;
                    pLocal7 = pLocal7->p10;
                }
                pLocal7->n08 = 1;
                pLocal1->n00 |= 32;
            }
        }
        pLocal3 = pLocal2;
        pLocal2 = pLocal2->p10;
    } while (nLocal4 == 0 && pLocal2 != pLocal1->pB8);
}
