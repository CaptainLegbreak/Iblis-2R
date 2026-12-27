// The Debug build's source for this function (Iblis-2R-Debug 0x1452AD400) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
namespace dbg_14517BF50 {
static __forceinline long long sub_000000014517BF50(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_143C60060 {
static __forceinline void* sub_0000000143C60060(int nArg1, int nArg2)
{
    return (void*)(((long long)nArg1 << 32) + (unsigned long long)(unsigned int)nArg2);
}

}
namespace dbg_143CBF810 {
struct Object_143CBF810;
struct Object_143CBF810
{
    virtual void Slot0();
    virtual void Slot1(void*);
};

static __forceinline void* sub_0000000143CBF810(Object_143CBF810** pArg1, Object_143CBF810* pArg2, void* pArg3)
{
    *pArg1 = pArg2;
    (*pArg1)->Slot1(pArg3);
    return pArg1;
}

}
namespace dbg_143CBFE50 {
struct Object_143CBFE50;
struct Object_143CBFE50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
};

static __forceinline void sub_0000000143CBFE50(Object_143CBFE50** pArg1)
{
    (*pArg1)->Slot2();
}

}
namespace dbg_145195260 {
struct sub_0000000145195260_Object
{
    long long field;    // +0x0
};

static __forceinline bool sub_0000000145195260(sub_0000000145195260_Object* pObject)
{
    return pObject->field != 0;
}

}
struct Object_143CBFE50;
struct Object_14517BF50;
struct Object_1452AD400;
struct Object_1452AD400_1;
struct Object_1452AD400_2;
struct Object_1452AD400_2
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, void*);
};
struct Object_1452AD400_1
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void*);
    virtual void Slot6(void*, void*, void*);
};
struct Object_1452AD400
{
    char _unk0x00[0x68];
    unsigned char n68;                      // 0x68
    char _unk0x69[0x2F];
    void* p98;                              // 0x98
    Object_1452AD400_1 tA0;                 // 0xA0
};
struct Object_14517BF50
{
    __forceinline void* operator->() { return (void*)(unsigned long long)dbg_14517BF50::sub_000000014517BF50((char*)this); }
};

static __forceinline void* sub_0000000143C60060(int a0, int a1) { return (void*)dbg_143C60060::sub_0000000143C60060(a0, a1); }
static __forceinline void* sub_0000000143CBF810(void* a0, void* a1, void* a2) { return (void*)dbg_143CBF810::sub_0000000143CBF810((dbg_143CBF810::Object_143CBF810**)a0, (dbg_143CBF810::Object_143CBF810*)a1, (void*)a2); }
static __forceinline void sub_0000000143CBFE50(Object_143CBFE50** a0) { dbg_143CBFE50::sub_0000000143CBFE50((dbg_143CBFE50::Object_143CBFE50**)a0); }
static __forceinline bool sub_0000000145195260(void* a0) { return dbg_145195260::sub_0000000145195260((dbg_145195260::sub_0000000145195260_Object*)a0); }

// 0x00000001412D5030
void sub_00000001412D5030(Object_1452AD400* pArg1, void* pArg2, void* pArg3, void* pArg4, void* pArg5)
{
    void* pLocal1;
    sub_0000000143CBF810(&pLocal1, pArg1->p98, nullptr);
    if (!pArg4 || !pArg5)
    {
        (&pArg1->tA0)->Slot6(pArg2, sub_0000000143C60060(5, 9), (void*)"[INTERNAL] Bad Parameters");
        sub_0000000143CBFE50((Object_143CBFE50**)(&pLocal1));
        return;
    }
    if (!sub_0000000145195260(&pArg1->n68))
    {
        (&pArg1->tA0)->Slot6(pArg2, sub_0000000143C60060(5, 12), (void*)"[INTERNAL] Not Connected.");
        sub_0000000143CBFE50((Object_143CBFE50**)(&pLocal1));
        return;
    }
    Object_1452AD400_2* pLocal2 = (Object_1452AD400_2*)((Object_14517BF50*)(&pArg1->n68))->operator->();
    pLocal2->Slot2(pArg4, pArg5);
    (&pArg1->tA0)->Slot5(pArg2);
    sub_0000000143CBFE50((Object_143CBFE50**)(&pLocal1));
}
