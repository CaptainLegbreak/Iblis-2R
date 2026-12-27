// The Debug build's source for this function (Iblis-2R-Debug 0x143EE95B0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstring>
namespace dbg_140FB3720 {
#define BC_ASSERT(...) ((void)0)
struct Object_143FD1660;
struct Object_143FD1660
{
    void* sub_0000000140FB3720();
    char _unk0x00[0x1];
    unsigned char m_init;                   // 0x01
};

__forceinline void* Object_143FD1660::sub_0000000140FB3720()
{
    BC_ASSERT(m_init);
    Object_143FD1660* pLocal1 = this;
    return pLocal1;
}
#undef BC_ASSERT
}
namespace dbg_140336310 {
static __forceinline void* sub_0000000140336310(char* pArg1)
{
    return *pArg1 ? (void*)strlen(pArg1) : nullptr;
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
namespace dbg_140384120 {
struct Object_140384120;
struct Object_140384120_1;
struct Object_140384120_1
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
};
struct Object_140384120
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
};

static __forceinline void* Handle_141293D00(Object_140384120* pArg1, Object_140384120_1* pArg2)
{
    pArg1->p00 = pArg2->p00;
    pArg1->p08 = pArg2->p08;
    return pArg1;
}

}
namespace dbg_1403E5730 {
static __forceinline long long sub_00000001403E5730(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_140396840 {
static __forceinline long long sub_0000000140396840(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_140691910 {
static __forceinline void* sub_00000001403E5730(void* a0) { return (void*)(unsigned long long)dbg_1403E5730::sub_00000001403E5730((char*)a0); }
static __forceinline void* sub_0000000140396840(void* a0) { return (void*)(unsigned long long)dbg_140396840::sub_0000000140396840((char*)a0); }
void* assign(void*, void*, void*);   // 0x00000001400648B0
// iblis: differs the debug build's source gives it this prototype

static __forceinline void* sub_0000000140691910(void* pArg1, void* pArg2)
{
    void* pLocal1 = sub_00000001403E5730(pArg2);
    void* pLocal2 = sub_0000000140396840(pArg2);
    return assign(pArg1, pLocal2, pLocal1);
}

}
namespace dbg_1415D8460 {
struct Object_140384120;
struct Object_140384120_1;
struct Object_1415D8460;
struct Object_1415D8460_1;
struct Object_1415D8460
{
    void* _unk0x00[3];
};
struct Object_1415D8460_1
{
    char _unk0x00[0x88];
    unsigned char n88;                  // 0x88
};

static __forceinline void* Handle_141293D00(Object_140384120* a0, Object_140384120_1* a1) { return (void*)dbg_140384120::Handle_141293D00((dbg_140384120::Object_140384120*)a0, (dbg_140384120::Object_140384120_1*)a1); }
static __forceinline void* sub_0000000140691910(void* a0, void* a1) { return (void*)dbg_140691910::sub_0000000140691910((void*)a0, (void*)a1); }
void sub_0000000140607800(void*);   // 0x0000000140607800
// iblis: differs the debug build's source gives it this prototype

static __forceinline void sub_00000001415D8460(Object_1415D8460_1* pArg1, void* pArg2)
{
    Object_1415D8460 tLocal2;
    void* pLocal1 = &tLocal2;
    sub_0000000140691910(&pArg1->n88, Handle_141293D00((Object_140384120*)pLocal1, (Object_140384120_1*)pArg2));
    sub_0000000140607800(pArg1);
}

}
namespace dbg_143EE9CB0 {
struct Object_143EE9CB0;
struct Object_143EE9CB0_1;
struct Object_143EE9CB0_2;
struct Object_143EE9CB0_3;
struct Object_143EE9CB0_3
{
    void* _unk0x00[2];
};
struct Object_143EE9CB0_2
{
    void* _unk0x00[2];
};
struct Object_143EE9CB0_1
{
    void* _unk0x00[2];
};
struct Object_143EE9CB0
{
    char _unk0x00[0x1B8];
    void* p1B8;                             // 0x1B8
    char _unk0x1C0[0x119];
    unsigned char n2D9;                     // 0x2D9
};

static __forceinline void* sub_0000000140384160_Arg(void* a0, void* a1) { return (void*)dbg_140384160::blz::string::from_c_str((dbg_140384160::Object_140384160*)a0, (void*)a1); }
struct StringView_1401A9400;
void* sub_0000000140477D70(StringView_1401A9400 const*);   // 0x0000000140477D70
static __forceinline void* Call_sub_0000000140477D70(void* a0) { return (void*)sub_0000000140477D70((StringView_1401A9400 const*)a0); }
static __forceinline void* sub_0000000140FB3720(void* a0) { return (void*)((dbg_140FB3720::Object_143FD1660*)a0)->sub_0000000140FB3720(); }
static __forceinline void sub_00000001415D8460(void* a0, void* a1) { dbg_1415D8460::sub_00000001415D8460((dbg_1415D8460::Object_1415D8460_1*)a0, (void*)a1); }

static __forceinline void sub_0000000143EE9CB0(Object_143EE9CB0* pArg1)
{
    if (pArg1->p1B8)
    {
        void* pLocal1 = pArg1->p1B8;
        void* pLocal2;
        if (*(unsigned char*)sub_0000000140FB3720(&pArg1->n2D9))
        {
            Object_143EE9CB0_1 tLocal3;
            Object_143EE9CB0_1* pLocal4 = &tLocal3;
            pLocal2 = Call_sub_0000000140477D70(sub_0000000140384160_Arg(pLocal4, (void*)"CloseRewardsButton"));
        }
        else
        {
            Object_143EE9CB0_2 tLocal5;
            Object_143EE9CB0_2* pLocal6 = &tLocal5;
            pLocal2 = Call_sub_0000000140477D70(sub_0000000140384160_Arg(pLocal6, (void*)"ViewRewardsButton"));
        }
        Object_143EE9CB0_3 tLocal7;
        sub_0000000140384160_Arg(&tLocal7, pLocal2);
        sub_00000001415D8460(pLocal1, &tLocal7);
    }
}

}
struct Object_1415FD020;
struct Object_143EDD260;
struct Object_143EE9A90;
struct Object_143EE9CB0;
struct Object_143EE95B0;
struct Object_143EE95B0_1;
struct Object_143EE95B0
{
    char _unk0x00[0x1B0];
    void* p1B0;                         // 0x1B0
    char _unk0x1B8[0x121];
    unsigned char n2D9;                 // 0x2D9
};
struct Object_143EE95B0_1
{
    unsigned char n00;                  // 0x00
};

void sub_0000000140130EC0(unsigned int, bool);   // 0x0000000140130EC0
static __forceinline void Call_sub_0000000140130EC0(int a0, unsigned char a1) { sub_0000000140130EC0((unsigned int)a0, (bool)a1); }
static __forceinline void* sub_0000000140FB3720(void* a0) { return (void*)((dbg_140FB3720::Object_143FD1660*)a0)->sub_0000000140FB3720(); }
struct Object;
void sub_000000014060C1B0(Object*, unsigned char);   // 0x000000014060C1B0
static __forceinline void Call_sub_000000014060C1B0(Object_1415FD020* a0, unsigned char a1) { sub_000000014060C1B0((Object*)a0, (unsigned char)a1); }
struct Object_140C48680;
void sub_0000000140C8EE70(Object_140C48680*);   // 0x0000000140C8EE70
static __forceinline void Call_sub_0000000140C8EE70(Object_143EDD260* a0) { sub_0000000140C8EE70((Object_140C48680*)a0); }
void sub_0000000140C42550(Object_143EE9A90*);   // 0x0000000140C42550
static __forceinline void sub_0000000143EE9CB0(Object_143EE9CB0* a0) { dbg_143EE9CB0::sub_0000000143EE9CB0((dbg_143EE9CB0::Object_143EE9CB0*)a0); }

// 0x0000000140C423E0
void sub_0000000140C423E0(Object_143EE95B0* pArg1)
{
    Call_sub_0000000140C8EE70((Object_143EDD260*)pArg1);
    sub_0000000140C42550((Object_143EE9A90*)pArg1);
    if (pArg1->p1B0)
    {
        void* pLocal1 = pArg1->p1B0;
        unsigned char nLocal2 = ((Object_143EE95B0_1*)sub_0000000140FB3720(&pArg1->n2D9))->n00;
        Call_sub_000000014060C1B0((Object_1415FD020*)pLocal1, nLocal2);
        sub_0000000143EE9CB0((Object_143EE9CB0*)pArg1);
    }
    Call_sub_0000000140130EC0(0, 1);
}
