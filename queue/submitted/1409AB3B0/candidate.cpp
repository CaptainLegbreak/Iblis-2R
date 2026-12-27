// The Debug build's source for this function (Iblis-2R-Debug 0x1432C8D80) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1432C9760 {
struct Object_14352DE30;
struct Object_14352DE30_1;
struct Object_14352DE30_1
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(void*);
};
struct Object_14352DE30
{
    virtual void Slot0(int);
};

static __forceinline void sub_00000001432C9760(Object_14352DE30_1* pArg1, Object_14352DE30* pArg2)
{
    if (pArg2)
    {
        Object_14352DE30* pLocal1 = pArg2;
        pLocal1->Slot0(0);
        pArg1->Slot4(pLocal1);
    }
}

}
struct Object_1432C8D80;
struct Object_1432C8D80
{
    char _unk0x00[0x10];
    void* p10;                              // 0x10
};

static __forceinline void sub_00000001432C9760(void* a0, void* a1) { dbg_1432C9760::sub_00000001432C9760((dbg_1432C9760::Object_14352DE30_1*)a0, (dbg_1432C9760::Object_14352DE30*)a1); }

// 0x00000001409AB3B0
void sub_00000001409AB3B0(Object_1432C8D80* pArg1, void* pArg2)
{
    sub_00000001432C9760(pArg1->p10, pArg2);
}
