struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_14051E470;
void sub_000000014051E470(Element_14051E470* pFirst, Element_14051E470* pLast);   // 0x000000014051E470
struct sub_000000014051E4F0_Entry;
void sub_000000014051E4F0(sub_000000014051E4F0_Entry* pFirst, sub_000000014051E4F0_Entry* pLast);   // 0x000000014051E4F0
struct Array_14051D470;
void sub_000000014051D470(Array_14051D470* pArray);   // 0x000000014051D470
struct Array_140235B10;
void sub_0000000140235B10(Array_140235B10* pArray);   // 0x0000000140235B10

// An array; a negative capacity means that it doesn't own its memory.
template <class T> struct Array_14051A180
{
    T* pData;                               // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline void Free()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};
struct ItemA { char a[0x70]; };
struct ItemB { char a[0xB0]; };

struct Object_14051A180
{
    Array_14051A180<char> t00;              // 0x000
    Array_14051A180<char> t18;              // 0x018
    Array_14051A180<char> t30;              // 0x030
    Array_14051A180<char> t48;              // 0x048
    Array_14051A180<char> t60;              // 0x060
    Array_14051A180<char> t78;              // 0x078
    Array_14051A180<char> t90;              // 0x090
    Array_14051A180<char> tA8;              // 0x0A8
    char tC0[0x18];                         // 0x0C0
    char tD8[0x20];                         // 0x0D8
    Array_14051A180<ItemB> tF8;             // 0x0F8
    char pad110[8];
    Array_14051A180<ItemB> t118;            // 0x118
    char pad130[8];
    Array_14051A180<ItemA> t138;            // 0x138
};

// Destructor: lets go of the object's arrays from the last to the first.
// 0x000000014051A180
void sub_000000014051A180(Object_14051A180* pThis)
{
    sub_000000014051E470((Element_14051E470*)pThis->t138.pData, (Element_14051E470*)(pThis->t138.pData + pThis->t138.nSize));
    pThis->t138.Free();
    sub_000000014051E4F0((sub_000000014051E4F0_Entry*)pThis->t118.pData, (sub_000000014051E4F0_Entry*)(pThis->t118.pData + pThis->t118.nSize));
    pThis->t118.Free();
    sub_000000014051E4F0((sub_000000014051E4F0_Entry*)pThis->tF8.pData, (sub_000000014051E4F0_Entry*)(pThis->tF8.pData + pThis->tF8.nSize));
    pThis->tF8.Free();
    sub_000000014051D470((Array_14051D470*)pThis->tD8);
    sub_0000000140235B10((Array_140235B10*)pThis->tC0);
    pThis->tA8.Free();
    pThis->t90.Free();
    pThis->t78.Free();
    pThis->t60.Free();
    pThis->t48.Free();
    pThis->t30.Free();
    pThis->t18.Free();
    pThis->t00.Free();
}
