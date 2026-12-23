struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct WidgetAllocator_14021CD70:IAllocator_415AEB00{};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
void sub_000000014005F410(void*,unsigned long long); // 0x000000014005F410
// iblis: differs observed sized delete passes pointer RCX and the object size in EDX; old empty autogen void() omits parameters.

extern const char g_0000000141746A08[];   // 0x0000000141746A08
extern const char g_0000000141740528[];   // 0x0000000141740528
extern void* g_000000014173F178[];   // 0x000000014173F178

struct sub_00000001401C8AB0_Obj;
void sub_00000001401C8AB0(sub_00000001401C8AB0_Obj* pThis);   // 0x00000001401C8AB0
struct Owner_1401C8C90;
void sub_00000001401C8B20(Owner_1401C8C90* pObject);   // 0x00000001401C8B20
void sub_00000001401C89E0(void* pObject);   // 0x00000001401C89E0

struct Object_0000000140666FD0
{
    ~Object_0000000140666FD0();   // 0x0000000140666FD0
};

struct Object_140688160
{
    ~Object_140688160();   // 0x0000000140688160
};

struct Panel_1406C73B0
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
// 0x00000001406C73B0
Panel_1406C73B0* sub_00000001406C73B0(Panel_1406C73B0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141746A08;
    sub_00000001401C8AB0(reinterpret_cast<sub_00000001401C8AB0_Obj*>(pThis->aView));
    pThis->pSecondLabelVtbl = g_0000000141740528;
    sub_00000001401C8B20(reinterpret_cast<Owner_1401C8C90*>(&pThis->pSecondLabelVtbl));
    pThis->pFirstLabelVtbl = g_0000000141740528;
    sub_00000001401C8B20(reinterpret_cast<Owner_1401C8C90*>(&pThis->pFirstLabelVtbl));
    pThis->pSecondTreeVtbl = g_000000014173F178;
    reinterpret_cast<Object_0000000140666FD0*>(&pThis->pSecondTreeVtbl)->~Object_0000000140666FD0();
    pThis->pFirstTreeVtbl = g_000000014173F178;
    reinterpret_cast<Object_0000000140666FD0*>(&pThis->pFirstTreeVtbl)->~Object_0000000140666FD0();
    sub_00000001401C89E0(pThis->aList);
    reinterpret_cast<Object_140688160*>(pThis)->~Object_140688160();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
        {
            ((WidgetAllocator_14021CD70*)((char*)&g_0000000141A87F18))->Free(pThis);
            return pThis;
        }
        sub_000000014005F410(pThis, 0x1FC8);
    }
    return pThis;
}
