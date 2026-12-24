struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_1404B0140;
void sub_00000001404B0140(Element_1404B0140* pFirst, Element_1404B0140* pLast);   // 0x00000001404B0140
struct sub_00000001404B01C0_Entry;
void sub_00000001404B01C0(sub_00000001404B01C0_Entry* pFirst, sub_00000001404B01C0_Entry* pLast);   // 0x00000001404B01C0
struct Array_1404AF140;
void sub_00000001404AF140(Array_1404AF140* pArray);   // 0x00000001404AF140
struct Array_1401F0DC0;
void sub_00000001401F0DC0(Array_1401F0DC0* pArray);   // 0x00000001401F0DC0

// An array; a negative capacity means that it doesn't own its memory.
template <class T> struct Array_1404ABDF0
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline void Free()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};
struct ItemA { char a[0x70]; };
struct ItemB { char a[0xB0]; };

struct Object_1404ABDF0
{
    Array_1404ABDF0<char> t00;              // 0x000
    Array_1404ABDF0<char> t18;              // 0x018
    Array_1404ABDF0<char> t30;              // 0x030
    Array_1404ABDF0<char> t48;              // 0x048
    Array_1404ABDF0<char> t60;              // 0x060
    Array_1404ABDF0<char> t78;              // 0x078
    Array_1404ABDF0<char> t90;              // 0x090
    Array_1404ABDF0<char> tA8;              // 0x0A8
    char tC0[0x18];                         // 0x0C0
    char tD8[0x20];                         // 0x0D8
    Array_1404ABDF0<ItemB> tF8;             // 0x0F8
    char pad110[8];
    Array_1404ABDF0<ItemB> t118;            // 0x118
    char pad130[8];
    Array_1404ABDF0<ItemA> t138;            // 0x138
};

// Destructor: lets go of the object's arrays from the last to the first.
// 0x00000001404ABDF0
void sub_00000001404ABDF0(Object_1404ABDF0* pThis)
{
    sub_00000001404B0140((Element_1404B0140*)pThis->t138.pData, (Element_1404B0140*)(pThis->t138.pData + pThis->t138.nSize));
    pThis->t138.Free();
    sub_00000001404B01C0((sub_00000001404B01C0_Entry*)pThis->t118.pData, (sub_00000001404B01C0_Entry*)(pThis->t118.pData + pThis->t118.nSize));
    pThis->t118.Free();
    sub_00000001404B01C0((sub_00000001404B01C0_Entry*)pThis->tF8.pData, (sub_00000001404B01C0_Entry*)(pThis->tF8.pData + pThis->tF8.nSize));
    pThis->tF8.Free();
    sub_00000001404AF140((Array_1404AF140*)pThis->tD8);
    sub_00000001401F0DC0((Array_1401F0DC0*)pThis->tC0);
    pThis->tA8.Free();
    pThis->t90.Free();
    pThis->t78.Free();
    pThis->t60.Free();
    pThis->t48.Free();
    pThis->t30.Free();
    pThis->t18.Free();
    pThis->t00.Free();
}
