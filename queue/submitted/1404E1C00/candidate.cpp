// Destructor of a screen: releases its sixteen handles and the main one, then the five strings and the sixteen entries go,
// last to first, and the base widget is destroyed.
void sub_00000001405F51C0(int nHandle);   // 0x00000001405F51C0
void sub_0000000140064A00(void* pEntry);   // 0x0000000140064A00
struct Object_1406579A0;
void sub_0000000140666FD0(Object_1406579A0* pThis);   // 0x0000000140666FD0
// iblis: differs the base destructor, called here as a plain function on the object (as 0x14014D530 does)
extern void* g_0000000141736FD8[];   // 0x0000000141736FD8

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_1404E1C00
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
    ~String_1404E1C00()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
struct Entry_1404E1C00
{
    char aData[0xB8];
    ~Entry_1404E1C00() { sub_0000000140064A00(this); }
};
struct Base_1404E1C00
{
    void** pVtbl;                   // 0x00
    char aPad008[0x88];
    ~Base_1404E1C00() { sub_0000000140666FD0(reinterpret_cast<Object_1406579A0*>(this)); }
};
struct Screen_1404E1C00 : Base_1404E1C00
{
    Entry_1404E1C00 aEntries[16];   // 0x090
    char aPadC10[0x148];
    String_1404E1C00 tFirst;        // 0xD58
    char aPadD80[8];
    String_1404E1C00 tSecond;       // 0xD88
    String_1404E1C00 tThird;        // 0xDB0
    String_1404E1C00 tFourth;       // 0xDD8
    String_1404E1C00 tFifth;        // 0xE00
    char aPadE28[0x28];
    int nMain;                      // 0xE50
    int aHandles[16];               // 0xE54
    ~Screen_1404E1C00();
};

// 0x00000001404E1C00
Screen_1404E1C00::~Screen_1404E1C00()
{
    pVtbl = g_0000000141736FD8;
    for (int& nHandle : aHandles)
        sub_00000001405F51C0(nHandle);
    sub_00000001405F51C0(nMain);
}
