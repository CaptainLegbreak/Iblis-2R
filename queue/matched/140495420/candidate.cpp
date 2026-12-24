// Destructor of a screen: releases its sixteen handles and the main one, then the five strings and the sixteen entries go,
// last to first, and the base widget is destroyed.
void sub_00000001405863A0(int nHandle);   // 0x00000001405863A0
void sub_000000014005FB00(void* pEntry);   // 0x000000014005FB00
struct Object_1405E8060;
void sub_00000001405F7690(Object_1405E8060* pThis);   // 0x00000001405F7690
// iblis: differs the base destructor, called here as a plain function on the object (as 0x1401222A0 does)
extern void* g_000000014164A4C0[];   // 0x000000014164A4C0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_140495420
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
    ~String_140495420()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
struct Entry_140495420
{
    char aData[0xB8];
    ~Entry_140495420() { sub_000000014005FB00(this); }
};
struct Base_140495420
{
    void** pVtbl;                   // 0x00
    char aPad008[0x88];
    ~Base_140495420() { sub_00000001405F7690(reinterpret_cast<Object_1405E8060*>(this)); }
};
struct Screen_140495420 : Base_140495420
{
    Entry_140495420 aEntries[16];   // 0x090
    char aPadC10[0x148];
    String_140495420 tFirst;        // 0xD58
    char aPadD80[8];
    String_140495420 tSecond;       // 0xD88
    String_140495420 tThird;        // 0xDB0
    String_140495420 tFourth;       // 0xDD8
    String_140495420 tFifth;        // 0xE00
    char aPadE28[0x28];
    int nMain;                      // 0xE50
    int aHandles[16];               // 0xE54
    ~Screen_140495420();
};

// 0x0000000140495420
Screen_140495420::~Screen_140495420()
{
    pVtbl = g_000000014164A4C0;
    for (int& nHandle : aHandles)
        sub_00000001405863A0(nHandle);
    sub_00000001405863A0(nMain);
}
