// The Debug build's source for this function (Iblis-2R-Debug 0x143EE9850) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include <cstring>
namespace dbg_140336270 {
struct Interface_1416D7770
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
static __forceinline void* Call_sub_0000000140B3AC60() { return (void*)sub_0000000140B3AC60(); }

static __forceinline void sub_0000000140336270(void* pArg1, void* pArg2)
{
    void* pLocal1 = Call_sub_0000000140B3AC60();
    ((Interface_1416D7770*)pLocal1)->vf4(pArg2);
}

}
namespace dbg_1403359D0 {
struct Object_1403359D0;
struct Object_1403359D0
{
    void* p00;                              // 0x00
    char _unk0x08[0x8];
    unsigned long long n10;                 // 0x10
};

static __forceinline void sub_0000000140336270(void* a0, void* a1) { dbg_140336270::sub_0000000140336270((void*)a0, (void*)a1); }

static __forceinline void sub_00000001403359D0(Object_1403359D0* pArg1)
{
    if (!(pArg1->n10 >> 63 & 1))
        sub_0000000140336270(pArg1, pArg1->p00);
}

}
namespace dbg_140335510 {
struct UNIT;

static __forceinline UNIT* sub_00000001403359D0(UNIT* a0) { dbg_1403359D0::sub_00000001403359D0((dbg_1403359D0::Object_1403359D0*)a0); return (UNIT*)0; }

static __forceinline UNIT* sub_0000000140335510(UNIT* pUnit)
{
    return sub_00000001403359D0(pUnit);
}

}
namespace dbg_140335370 {
static __forceinline void* sub_0000000140335370(void* pValue)
{
    return pValue;
}

}
namespace dbg_140335D30 {
struct Object_140335D30;
struct Object_140335D30
{
    unsigned char* p00;                     // 0x00
    void* p08;                              // 0x08
    long long n10;                          // 0x10
    unsigned char n18;                      // 0x18
};

static __forceinline void sub_0000000140335D30(Object_140335D30* pArg1)
{
    pArg1->p08 = nullptr;
    pArg1->p00 = &pArg1->n18;
    pArg1->n10 = pArg1->n10 & 0x8000000000000000 | 0xF;
    pArg1->n10 |= (long long)0x8000000000000000;
    pArg1->p00[0] = 0;
}

}
namespace dbg_140339830 {
static __forceinline void* sub_0000000140335370(void* a0) { return (void*)dbg_140335370::sub_0000000140335370((void*)a0); }
static __forceinline void sub_0000000140335D30(void* a0) { dbg_140335D30::sub_0000000140335D30((dbg_140335D30::Object_140335D30*)a0); }

static __forceinline void* sub_0000000140339830(void* pArg1)
{
    sub_0000000140335370(pArg1);
    sub_0000000140335D30(pArg1);
    return pArg1;
}

}
namespace dbg_14033DC20 {
static __forceinline long long sub_000000014033DC20(char* pThis)
{
    return *(long long*)(pThis + 0);
}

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
namespace dbg_140367460 {
static __forceinline long long sub_0000000140367460(char* pThis)
{
    return *(long long*)(pThis + 16);
}

}
namespace dbg_1406993F0 {
struct Object_14037AB60;
struct Object_14037AB60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void* Slot11();
};

static __forceinline void* sub_0000000140367460(void* a0) { return (void*)(unsigned long long)dbg_140367460::sub_0000000140367460((char*)a0); }
struct WidgetType;
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0
static __forceinline void* Call_sub_00000001406063D0() { return (void*)sub_00000001406063D0(); }

static __forceinline void* sub_00000001406993F0(Object_14037AB60* pArg1)
{
    if (pArg1)
    {
        void* pLocal1 = Call_sub_00000001406063D0();
        void* pLocal2 = pArg1->Slot11();
        while (pLocal2)
        {
            if (pLocal2 == pLocal1)
                return pArg1;
            pLocal2 = sub_0000000140367460(pLocal2);
        }
    }
    return nullptr;
}

}
namespace dbg_14069D660 {
static __forceinline void* sub_00000001406993F0(void* a0) { return (void*)dbg_1406993F0::sub_00000001406993F0((dbg_1406993F0::Object_14037AB60*)a0); }
struct Widget;
Widget* UI_FindDescendantByName(Widget*, char const*);   // 0x00000001405F7CC0
static __forceinline void* Call_UI_FindDescendantByName(void* a0, void* a1) { return (void*)UI_FindDescendantByName((Widget*)a0, (char const*)a1); }

static __forceinline void* sub_000000014069D660(void* pArg1, void* pArg2)
{
    return sub_00000001406993F0(Call_UI_FindDescendantByName(pArg1, pArg2));
}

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
namespace dbg_140366610 {
struct Object_14037AB60;
struct Object_14037AB60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void* Slot11();
};

static __forceinline void* sub_0000000140367460(void* a0) { return (void*)(unsigned long long)dbg_140367460::sub_0000000140367460((char*)a0); }
struct EnumType_0000000140122310;
EnumType_0000000140122310* sub_0000000140605420();   // 0x0000000140605420
static __forceinline void* Call_sub_0000000140605420() { return (void*)sub_0000000140605420(); }

static __forceinline void* sub_0000000140366610(Object_14037AB60* pArg1)
{
    if (pArg1)
    {
        void* pLocal1 = Call_sub_0000000140605420();
        void* pLocal2 = pArg1->Slot11();
        while (pLocal2)
        {
            if (pLocal2 == pLocal1)
                return pArg1;
            pLocal2 = sub_0000000140367460(pLocal2);
        }
    }
    return nullptr;
}

}
namespace dbg_143EEB510 {
static __forceinline void* sub_0000000140366610(void* a0) { return (void*)dbg_140366610::sub_0000000140366610((dbg_140366610::Object_14037AB60*)a0); }
struct Widget;
Widget* UI_FindDescendantByName(Widget*, char const*);   // 0x00000001405F7CC0
static __forceinline void* Call_UI_FindDescendantByName(void* a0, void* a1) { return (void*)UI_FindDescendantByName((Widget*)a0, (char const*)a1); }

static __forceinline void* sub_0000000143EEB510(void* pArg1, void* pArg2)
{
    return sub_0000000140366610(Call_UI_FindDescendantByName(pArg1, pArg2));
}

}
namespace dbg_143F9BB80 {
struct Object_143F9BB80;
struct Object_143F9BB80
{
    char _unk0x00[0x84];
    unsigned short n84;                     // 0x84
    unsigned short n86;                     // 0x86
};

static __forceinline float sub_0000000143F9BB80(Object_143F9BB80* pArg1)
{
    if (pArg1->n86 > 0 && pArg1->n84 <= pArg1->n86)
        return (float)pArg1->n84 / (float)pArg1->n86;
    return 0.0f;
}

}
struct Buffer;
struct Object_140384160;
struct Object_1415B8DB0_1;
struct Object_1415D8460_1;
struct Object_143F9BB80;
struct Object_143EE9850;
struct Object_143EE9850_1;
struct Object_143EE9850_2;
struct Object_143EE9850_3;
struct Object_143EE9850
{
    char _unk0x00[0x200];
    unsigned char n200;                 // 0x200
};
struct Object_143EE9850_1
{
    long long _unk0x00[5];
};
struct Object_143EE9850_2
{
    void* _unk0x00[1];
    unsigned short _unk0x08;
};
struct Object_143EE9850_3
{
    void* _unk0x00[2];
};
struct Interface_143EE9850
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};

static __forceinline void FreeBuffer(Buffer& a0) { dbg_140335510::sub_0000000140335510((dbg_140335510::UNIT*)&a0); }
static __forceinline void* InlineString16(void* a0) { return (void*)dbg_140339830::sub_0000000140339830((void*)a0); }
static __forceinline void* c_str(void* a0) { return (void*)(unsigned long long)dbg_14033DC20::sub_000000014033DC20((char*)a0); }
static __forceinline void* from_c_str(Object_140384160* a0, void* a1) { return (void*)dbg_140384160::blz::string::from_c_str((dbg_140384160::Object_140384160*)a0, (void*)a1); }
void* sub_0000000140084AD0(void*, void*, ...);   // 0x0000000140084AD0
// iblis: differs the debug build's source gives it this prototype
static __forceinline void* sub_000000014069D660(void* a0, void* a1) { return (void*)dbg_14069D660::sub_000000014069D660((void*)a0, (void*)a1); }
struct StringView_1401A9400;
void* sub_0000000140477D70(StringView_1401A9400 const*);   // 0x0000000140477D70
static __forceinline void* Call_sub_0000000140477D70(void* a0) { return (void*)sub_0000000140477D70((StringView_1401A9400 const*)a0); }
void SetFill(Object_1415B8DB0_1*, float);   // 0x00000001406056C0
// iblis: differs the debug build's source gives it this prototype
static __forceinline void sub_00000001415D8460(Object_1415D8460_1* a0, void* a1) { dbg_1415D8460::sub_00000001415D8460((dbg_1415D8460::Object_1415D8460_1*)a0, (void*)a1); }
static __forceinline void* sub_0000000143EEB510(void* a0, void* a1) { return (void*)dbg_143EEB510::sub_0000000143EEB510((void*)a0, (void*)a1); }
static __forceinline float sub_0000000143F9BB80(Object_143F9BB80* a0) { return dbg_143F9BB80::sub_0000000143F9BB80((dbg_143F9BB80::Object_143F9BB80*)a0); }

// 0x0000000140C426E0
void sub_0000000140C426E0(Object_143EE9850* pArg1)
{
    float fLocal1 = sub_0000000143F9BB80((Object_143F9BB80*)(&pArg1->n200));
    void* pLocal2 = sub_0000000143EEB510(pArg1, (void*)"ChronicleCompletionProgressBar");
    if (pLocal2)
    {
        SetFill((Object_1415B8DB0_1*)pLocal2, fLocal1);
        ((Interface_143EE9850*)pLocal2)->vf3();
    }
    void* pLocal3 = sub_000000014069D660(pArg1, (void*)"CompletionText");
    if (pLocal3)
    {
        Object_143EE9850_1 tLocal4;
        InlineString16(&tLocal4);
        Object_143EE9850_2 tLocal6;
        void* pLocal5 = &tLocal6;
        sub_0000000140084AD0(&tLocal4, Call_sub_0000000140477D70(from_c_str((Object_140384160*)pLocal5, (void*)"ChronicleEntryCompletePercent")), (int)(fLocal1 * 100.0f));
        Object_143EE9850_3 tLocal7;
        from_c_str((Object_140384160*)(&tLocal7), c_str(&tLocal4));
        sub_00000001415D8460((Object_1415D8460_1*)pLocal3, &tLocal7);
        FreeBuffer(*(Buffer*)(&tLocal4));
    }
}
