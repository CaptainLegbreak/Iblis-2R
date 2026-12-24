struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct WidgetAllocator_1401D9640:IAllocator_415AEB00{};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
void sub_0000000140063C80(void*,unsigned long long); // 0x0000000140063C80
// iblis: differs observed sized delete passes pointer RCX and the object size in EDX; old empty autogen void() omits parameters.

extern const char g_0000000141659E30[];   // 0x0000000141659E30
extern const char g_00000001416538A0[];   // 0x00000001416538A0
extern void* g_00000001416524E8[];   // 0x00000001416524E8

struct sub_0000000140186690_Obj;
void sub_0000000140186690(sub_0000000140186690_Obj* pThis);   // 0x0000000140186690
struct Owner_140186870;
void sub_0000000140186700(Owner_140186870* pObject);   // 0x0000000140186700
void sub_00000001401865C0(void* pObject);   // 0x00000001401865C0

struct Object_00000001405F7690
{
    ~Object_00000001405F7690();   // 0x00000001405F7690
};

struct Object_140618770
{
    ~Object_140618770();   // 0x0000000140618770
};

struct Panel_140657A50
{
    const void* pVtbl;                      // 0x0000
    char unk0x0008[0x5C8 - 0x8];
    char aList[0x710 - 0x5C8];              // 0x05C8
    const void* pFirstTreeVtbl;             // 0x0710
    char unk0x0718[0x7C0 - 0x718];
    const void* pSecondTreeVtbl;            // 0x07C0
    char unk0x07C8[0x870 - 0x7C8];
    const void* pFirstLabelVtbl;            // 0x0870
    char unk0x0878[0x1300 - 0x878];
    const void* pSecondLabelVtbl;           // 0x1300
    char unk0x1308[0x1D90 - 0x1308];
    char aView[0x1FC8 - 0x1D90];            // 0x1D90
};

// Scalar deleting destructor: tears the members down in reverse order (each label and tree falling back to its base
// vtable first), runs the base destructor, then frees the 0x1FC8-byte panel through the widget allocator, or through
// the sized delete when asked.
// 0x0000000140657A50
Panel_140657A50* sub_0000000140657A50(Panel_140657A50* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141659E30;
    sub_0000000140186690(reinterpret_cast<sub_0000000140186690_Obj*>(pThis->aView));
    pThis->pSecondLabelVtbl = g_00000001416538A0;
    sub_0000000140186700(reinterpret_cast<Owner_140186870*>(&pThis->pSecondLabelVtbl));
    pThis->pFirstLabelVtbl = g_00000001416538A0;
    sub_0000000140186700(reinterpret_cast<Owner_140186870*>(&pThis->pFirstLabelVtbl));
    pThis->pSecondTreeVtbl = g_00000001416524E8;
    reinterpret_cast<Object_00000001405F7690*>(&pThis->pSecondTreeVtbl)->~Object_00000001405F7690();
    pThis->pFirstTreeVtbl = g_00000001416524E8;
    reinterpret_cast<Object_00000001405F7690*>(&pThis->pFirstTreeVtbl)->~Object_00000001405F7690();
    sub_00000001401865C0(pThis->aList);
    reinterpret_cast<Object_140618770*>(pThis)->~Object_140618770();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
        {
            ((WidgetAllocator_1401D9640*)((char*)&g_0000000141998D18))->Free(pThis);
            return pThis;
        }
        sub_0000000140063C80(pThis, 0x1FC8);
    }
    return pThis;
}
