// The Debug build's source for this function (Iblis-2R-Debug 0x1416CBD10) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstring>
namespace dbg_140336310 {
static __forceinline void* sub_0000000140336310(char* pArg1)
{
    return *pArg1 ? (void*)strlen(pArg1) : nullptr;
}

}
namespace dbg_14033D8E0 {
static __forceinline void* sub_0000000140336310(void* a0) { return (void*)dbg_140336310::sub_0000000140336310((char*)a0); }
void* append(void*, void*, void*);   // 0x000000014005EEE0
// iblis: differs the debug build's source gives it this prototype

static __forceinline void* sub_000000014033D8E0(void* pArg1, void* pArg2)
{
    return append(pArg1, pArg2, sub_0000000140336310(pArg2));
}

}
namespace dbg_140384160 {
struct Object_140384160;
struct Object_140384160
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
};

static __forceinline void* sub_0000000140336310(void* a0) { return (void*)dbg_140336310::sub_0000000140336310((char*)a0); }

namespace blz { namespace string {
static __forceinline void* from_c_str(Object_140384160* pArg1, void* pArg2)
{
    pArg1->p00 = pArg2;
    pArg1->p08 = sub_0000000140336310(pArg2);
    return pArg1;
}
}}

}
namespace dbg_1403C2910 {
struct Object_14038C1A0;
struct Object_14038C1A0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
};

void* append(void*, void*, void*);   // 0x000000014005EEE0
// iblis: differs the debug build's source gives it this prototype

static __forceinline void* sub_00000001403C2910(void* pArg1, Object_14038C1A0* pArg2)
{
    return append(pArg1, pArg2->p00, pArg2->p08);
}

}
enum class Byte : unsigned char {};
struct Object_1416CBD10;
struct Object_1416CBD10_1;
struct Object_1416CBD10_2;
struct Object_1416CBD10_3;
struct Object_1416CBD10_4;
struct Object_1416CBD10_4
{
    void* _unk0x00[2];
};
struct Object_1416CBD10_3
{
    void* _unk0x00[2];
};
struct Object_1416CBD10_2
{
    void* _unk0x00[2];
};
struct Object_1416CBD10_1
{
    void* _unk0x00[2];
};
struct Object_1416CBD10
{
    void* _unk0x00[2];
};

static __forceinline void* sub_000000014033D8E0(void* a0, void* a1) { return (void*)dbg_14033D8E0::sub_000000014033D8E0((void*)a0, (void*)a1); }
static __forceinline void* sub_0000000140384160(void* a0, void* a1) { return (void*)dbg_140384160::blz::string::from_c_str((dbg_140384160::Object_140384160*)a0, (void*)a1); }
static __forceinline void* sub_00000001403C2910(void* a0, void* a1) { return (void*)dbg_1403C2910::sub_00000001403C2910((void*)a0, (dbg_1403C2910::Object_14038C1A0*)a1); }
struct StringView_0000000140077380;
// non-original: noalias, because the link had the body and saw that it changes nothing the caller reads
__declspec(noalias) char const* StrGetStringByKey(StringView_0000000140077380 const&);   // 0x0000000140477D70
static __forceinline void* Call_StrGetStringByKey(void* a0) { return (void*)StrGetStringByKey(*(StringView_0000000140077380*)a0); }

// 0x000000014065B8C0
void* sub_000000014065B8C0(void* pArg1, void* pArg2, void* pArg3, unsigned char nArg4, unsigned char nArg5, unsigned char nArg6)
{
    sub_00000001403C2910(pArg2, pArg3);
    sub_000000014033D8E0(pArg2, (void*)": ");
    Object_1416CBD10 tLocal1;
    Object_1416CBD10_1 tLocal2;
    Object_1416CBD10_2 tLocal3;
    Object_1416CBD10* pLocal4;
    Object_1416CBD10_1* pLocal5;
    Object_1416CBD10_2* pLocal6;
    switch (Byte(nArg4))
    {
    case Byte(1):
        pLocal6 = &tLocal3;
        sub_000000014033D8E0(pArg2, Call_StrGetStringByKey(sub_0000000140384160(pLocal6, (void*)"Classic")));
        break;
    case Byte(2):
        pLocal5 = &tLocal2;
        sub_000000014033D8E0(pArg2, Call_StrGetStringByKey(sub_0000000140384160(pLocal5, (void*)"Expansion")));
        break;
    case Byte(3):
        pLocal4 = &tLocal1;
        sub_000000014033D8E0(pArg2, Call_StrGetStringByKey(sub_0000000140384160(pLocal4, (void*)"Modern")));
        break;
    default:
        sub_000000014033D8E0(pArg2, (void*)"[unknown]");
    }
    sub_000000014033D8E0(pArg2, (void*)" ");
    Object_1416CBD10_3 tLocal7;
    Object_1416CBD10_3* pLocal8 = &tLocal7;
    sub_000000014033D8E0(pArg2, Call_StrGetStringByKey(sub_0000000140384160(pLocal8, nArg5 ? (void*)"LobbyLadder" : (void*)"Nonladder")));
    sub_000000014033D8E0(pArg2, (void*)" ");
    Object_1416CBD10_4 tLocal9;
    Object_1416CBD10_4* pLocal10 = &tLocal9;
    return sub_000000014033D8E0(pArg2, Call_StrGetStringByKey(sub_0000000140384160(pLocal10, nArg6 ? (void*)"strHardcore" : (void*)"Softcore")));
}
