struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_1400357E0() { pData = aBuffer; nCapacity = 15; bNotOwned = 1; nSize = 0; aBuffer[0] = 0; }
    __forceinline String_1400357E0(const String_1400357E0& o) { sub_000000014005CDB0(this, o.pData, o.nSize); }
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Key_1412F6380
{
    int nId;                                // 0x00
    String_1400357E0 tName;                 // 0x08
    int n30;                                // 0x30
    unsigned short n34;                     // 0x34

    __forceinline Key_1412F6380(int nKind, int nValue, unsigned short nCode) { nId = nKind; n30 = nValue; n34 = nCode; }
    __forceinline Key_1412F6380(const Key_1412F6380& o) : nId(o.nId), tName(o.tName), n30(o.n30), n34(o.n34) {}
};

struct CountMap_1412F6380;
// iblis: differs the same registers; this unit names the structs it points to after what it reads in them
int* sub_00000001412F3DE0(CountMap_1412F6380* pMap, Key_1412F6380* pKey);   // 0x00000001412F3DE0

struct Callable_1413135E0
{
    virtual void Slot0();
    virtual void Call(Key_1412F6380* pKey, bool* pbFirst);
};
struct Tagged14005F1C0
{
    union
    {
        unsigned long long nValue;          // the held object's address, bit 0 set when it is on the heap
        unsigned char bHeap : 1;
    };
};
// A bound function: the held object sits inside, or on the heap when bit 0 is set.
struct Function_1413135E0
{
    Tagged14005F1C0 tTagged;                // 0x00

    __forceinline Callable_1413135E0* Get() { return tTagged.bHeap ? (Callable_1413135E0*)(tTagged.nValue & ~1ull) : (Callable_1413135E0*)&tTagged; }
    __forceinline explicit operator bool() { return Get() != nullptr; }
    __forceinline void operator()(Key_1412F6380 tKey, bool bFirst) { Get()->Call(&tKey, &bFirst); }
};

struct Counter_1413135E0
{
    char unk0x000[0xC8];
    Function_1413135E0 tOnCount;            // 0xC8
    char unk0x0D0[0x138 - 0xD0];
    char tCounts[0x10];                     // 0x138
    unsigned long long nCounts;             // 0x148

    __forceinline void Count(int nValue, unsigned short nCode)
    {
        if (nCode < 0x400)
            return;
        Key_1412F6380 tKey(2, nValue, nCode);
        bool bFirst = nCounts == 0;
        ++*sub_00000001412F3DE0((CountMap_1412F6380*)tCounts, &tKey);
        if (tOnCount)
            tOnCount(tKey, bFirst);
    }

    void sub_00000001413135E0(int nValue, unsigned short nCode);
};

// Counts an event of kind 2 for a code of 0x400 or more, and tells the listener, which learns whether the map was empty.
// 0x00000001413135E0
void Counter_1413135E0::sub_00000001413135E0(int nValue, unsigned short nCode)
{
    if (!nValue)
        return;
    Count(nValue, nCode);
}
