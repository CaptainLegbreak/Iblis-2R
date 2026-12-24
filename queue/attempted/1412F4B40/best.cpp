struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_14007A040() { nSize = 0; pData = aBuffer; nCapacity = 15; bLocal = 1; aBuffer[0] = 0; }
    __forceinline ~String_14007A040()
    {
        if (!bLocal)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

// The last event: its kind, a name, its value and its code.
struct Key_1412F6380
{
    int nId;                                // 0x00
    String_14007A040 tName;                 // 0x08
    int n30;                                // 0x30
    unsigned short n34;                     // 0x34

    __forceinline Key_1412F6380(int nKind, int nValue, unsigned short nCode) { nId = nKind; n30 = nValue; n34 = nCode; }
    __forceinline Key_1412F6380& operator=(Key_1412F6380&& o)
    {
        nId = o.nId;
        tName.MoveFrom(o.tName);
        n30 = o.n30;
        n34 = o.n34;
        return *this;
    }
};

struct Counter_1413135E0
{
    void sub_00000001413135E0(int nValue, unsigned short nCode);   // 0x00000001413135E0
};

struct Owner_1412F4B40
{
    char unk0x000[0x68];
    Counter_1413135E0 tCounter;             // 0x068
    char unk0x069[0x2B0 - 0x69];
    Key_1412F6380 tLast;                    // 0x2B0
};

struct Callable_1412F4B40
{
    virtual void Slot0();
    virtual void Call(bool* pbFlag, unsigned short* pnCode);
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
struct Function_1412F4B40
{
    Tagged14005F1C0 tTagged;                // 0x00

    __forceinline Callable_1412F4B40* Get() { return tTagged.bHeap ? (Callable_1412F4B40*)(tTagged.nValue & ~1ull) : (Callable_1412F4B40*)&tTagged; }
    __forceinline void operator()(bool bFlag, unsigned short nCode) { Get()->Call(&bFlag, &nCode); }
};

struct Object_1412F4B40
{
    char unk0x00[0x8];
    Owner_1412F4B40* pOwner;                // 0x08
    Function_1412F4B40 tOnEvent;            // 0x10
    void sub_00000001412F4B40(const bool& bFlag, const int& nValue, const unsigned short& nCode);
};

// Records an event of kind 2 as the owner's last one and counts it when the flag is set, then tells the listener.
// 0x00000001412F4B40
void Object_1412F4B40::sub_00000001412F4B40(const bool& bFlag, const int& nValue, const unsigned short& nCode)
{
    // non-original: held in a one-member struct, which gives the original's register choice
    struct Holder_nValue { int value; };
    Holder_nValue t_nValue;
    t_nValue.value = nValue;
    struct Holder_nCode { unsigned short value; };
    Holder_nCode t_nCode;
    t_nCode.value = nCode;
    bool bThisFlag = bFlag;
    if (bThisFlag)
    {
        pOwner->tLast = Key_1412F6380(2, t_nValue.value, t_nCode.value);
        pOwner->tCounter.sub_00000001413135E0(t_nValue.value, t_nCode.value);
    }
    tOnEvent(bThisFlag, t_nCode.value);
}
