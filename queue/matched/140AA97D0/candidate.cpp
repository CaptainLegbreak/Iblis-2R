// Whether a file exists: puts the folder and the name together and asks for the path.
// iblis: std:c++17
// iblis: eh:sc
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
namespace dbg_14033DC20 {
static __forceinline long long sub_000000014033DC20(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_1419B8230 {
struct D2Record14005F300Strc
{
    void* pUnknown;                     // 0x00
    void* pField;                       // 0x08
};

static __forceinline void** sub_00000001419B8230(D2Record14005F300Strc* pRecord)
{
    return &pRecord->pField;
}

}
namespace dbg_140396840 {
static __forceinline long long sub_0000000140396840(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_1403E5730 {
static __forceinline long long sub_00000001403E5730(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_1434DEE10 {
struct Object_1434DEE10;
struct Object_1434DEE10
{
    unsigned char n00;                  // 0x00
};

void* append(void*, void*, void*);   // 0x000000014005EEE0
// iblis: differs the debug build's source gives it this prototype
static __forceinline void* sub_0000000140396840(void* a0) { return (void*)(unsigned long long)dbg_140396840::sub_0000000140396840((char*)a0); }
static __forceinline void* sub_00000001403E5730(void* a0) { return (void*)(unsigned long long)dbg_1403E5730::sub_00000001403E5730((char*)a0); }

static __forceinline void* sub_00000001434DEE10(void* pArg1, void* pArg2)
{
    return append(pArg1, sub_0000000140396840(pArg2), &((Object_1434DEE10*)sub_00000001403E5730(pArg2))->n00);
}

}
namespace dbg_140335350 {
static __forceinline void* sub_0000000140335350(void* pArg1, void* pArg2)
{
    return pArg1;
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
namespace dbg_1403397F0 {
static __forceinline void* sub_0000000140335350(void* a0, void* a1) { return (void*)dbg_140335350::sub_0000000140335350((void*)a0, (void*)a1); }
static __forceinline void sub_0000000140335D30(void* a0) { dbg_140335D30::sub_0000000140335D30((dbg_140335D30::Object_140335D30*)a0); }

static __forceinline void* sub_00000001403397F0(void* pArg1, void* pArg2)
{
    sub_0000000140335350(pArg1, pArg2);
    sub_0000000140335D30(pArg1);
    return pArg1;
}

}
namespace dbg_14033EFC0 {
static __forceinline long long sub_000000014033EFC0(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_140362620 {
static __forceinline long long sub_0000000140362620(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_140361310 {
struct Object_140361310;
struct Object_140361310
{
    char _unk0x00[0x10];
    void* p10;                          // 0x10
};

static __forceinline void sub_0000000140361310(Object_140361310* pArg1)
{
    pArg1->p10 = (void*)((long long)pArg1->p10 & 0x8000000000000000ULL | 154);
    pArg1->p10 = (void*)((long long)pArg1->p10 | 0x8000000000000000ULL);
}

}
namespace dbg_140336000 {
struct Object_140336000;
struct Object_140336000
{
    unsigned char* p00;                     // 0x00
    void* p08;                              // 0x08
};

static __forceinline void sub_0000000140336000(Object_140336000* pArg1, void* pArg2)
{
    pArg1->p00[(long long)pArg2] = 0;
    pArg1->p08 = pArg2;
}

}
namespace dbg_140336210 {
extern "C" void* memcpy(void*, const void*, unsigned long long);

static __forceinline void* sub_0000000140336210(void* pArg1, void* pArg2, unsigned long long nArg3)
{
    return nArg3 ? memcpy(pArg1, pArg2, nArg3) : pArg1;
}

}
namespace dbg_1403612A0 {
struct Object_140336000;
struct Object_140335CC0;
struct Object_140335CC0
{
    void* p00;                          // 0x00
};

static __forceinline void sub_0000000140361310(void* a0) { dbg_140361310::sub_0000000140361310((dbg_140361310::Object_140361310*)a0); }
static __forceinline void sub_0000000140336000(Object_140336000* a0, void* a1) { dbg_140336000::sub_0000000140336000((dbg_140336000::Object_140336000*)a0, (void*)a1); }
static __forceinline void* sub_0000000140336210(void* a0, void* a1, void* a2) { return (void*)dbg_140336210::sub_0000000140336210((void*)a0, (void*)a1, (unsigned long long)(unsigned long long)a2); }
void reserve(void*, void*);   // 0x000000014005CEA0
// iblis: differs the debug build's source gives it this prototype

static __forceinline void sub_00000001403612A0(Object_140335CC0* pArg1, void* pArg2, void* pArg3)
{
    sub_0000000140361310(pArg1);
    reserve(pArg1, pArg3);
    sub_0000000140336210(pArg1->p00, pArg2, pArg3);
    sub_0000000140336000((Object_140336000*)pArg1, pArg3);
}

}
namespace dbg_140426320 {
static __forceinline void sub_00000001403397F0(void* a0, void* a1) { dbg_1403397F0::sub_00000001403397F0((void*)a0, (void*)a1); }
static __forceinline void* sub_000000014033EFC0(void* a0) { return (void*)(unsigned long long)dbg_14033EFC0::sub_000000014033EFC0((char*)a0); }
static __forceinline void* sub_0000000140362620(void* a0) { return (void*)(unsigned long long)dbg_140362620::sub_0000000140362620((char*)a0); }
static __forceinline void sub_00000001403612A0(void* a0, void* a1, void* a2) { dbg_1403612A0::sub_00000001403612A0((dbg_1403612A0::Object_140335CC0*)a0, (void*)a1, (void*)a2); }

static __forceinline void* sub_0000000140426320(void* pArg1, void* pArg2)
{
    sub_00000001403397F0(pArg1, pArg2);
    void* pLocal1 = sub_000000014033EFC0(pArg2);
    void* pLocal2 = sub_0000000140362620(pArg2);
    sub_00000001403612A0(pArg1, pLocal2, pLocal1);
    return pArg1;
}

}
struct Object_140384120;
struct Object_140384120_1;
struct Object_143502870;
struct Object_143502870_1;
struct Object_140384120
{
    __forceinline Object_140384120(Object_140384120_1* a0) { dbg_140384120::Handle_141293D00((dbg_140384120::Object_140384120*)this, (dbg_140384120::Object_140384120_1*)a0); }
    Object_140384120(const Object_140384120&);
    void* _unk0x00[2];
};
struct Object_143502870
{
    char _unk0x00[0xC0];
};
struct Object_143502870_1
{
    char _unk0x00[0x88];
    void* p88;                          // 0x88
};

static __forceinline void* c_str(void* a0) { return (void*)(unsigned long long)dbg_14033DC20::sub_000000014033DC20((char*)a0); }
static __forceinline void* sub_00000001419B8230(void* a0) { return (void*)dbg_1419B8230::sub_00000001419B8230((dbg_1419B8230::D2Record14005F300Strc*)a0); }
static __forceinline void* sub_00000001434DEE10(void* a0, Object_140384120 a1) { return (void*)dbg_1434DEE10::sub_00000001434DEE10((void*)a0, (void*)&a1); }
bool sub_0000000140B4BEE0(const char*);   // 0x0000000140B4BEE0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// non-original name: an object with an empty destructor makes the compiler lay out the return as the original does.
struct ScopeObject
{
    ~ScopeObject() {}
};
struct Class_143502870_0
{
    __forceinline Class_143502870_0(void* a0) { dbg_140426320::sub_0000000140426320((void*)this, (void*)a0); }
    // 0x000000014005FB00
    __forceinline ~Class_143502870_0() noexcept(false)
    {
        ScopeObject tScope;   // non-original: no code, see ScopeObject
        if (nCapacity & 0x8000000000000000ull)
            return;
        void* pMemory = pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
    void* pData;                        // 0x00
    long long nSize;                    // 0x08
    long long nCapacity;                // 0x10, negative when the memory is not owned
    char _unk0x18[0xA8];
};

// 0x0000000140AA97D0
int sub_0000000140AA97D0(Object_143502870_1* pArg1, void* pArg2)
{
    Class_143502870_0 tLocal4(sub_00000001419B8230(pArg1));
    sub_00000001434DEE10((Object_143502870*)&tLocal4, Object_140384120((Object_140384120_1*)pArg2));
    return sub_0000000140B4BEE0((const char*)c_str((Object_143502870*)&tLocal4)) != 0;
}
