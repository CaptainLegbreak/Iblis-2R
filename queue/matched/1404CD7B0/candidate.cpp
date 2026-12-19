struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct TaggedSlot14008DC40;
void sub_000000014008DC40(TaggedSlot14008DC40* pSlot);   // 0x000000014008DC40

// A callback member; its storage is released by 0x14008DC40.
struct Callback_1404CD7B0
{
    unsigned long long nTagged;
    char pad8[0x20];

    ~Callback_1404CD7B0()
    {
        sub_000000014008DC40((TaggedSlot14008DC40*)this);
    }
};

// A string with inline storage; the characters are freed only when the capacity is not negative.
struct String_1404CD7B0
{
    char* pData;                            // +0x00
    unsigned long long nSize;               // +0x08
    long long nCapacity;                    // +0x10

    ~String_1404CD7B0()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Record_1404CD7B0
{
    char pad00[0x18];
    Callback_1404CD7B0 tCallback;           // 0x018
    String_1404CD7B0 tName;                 // 0x040
    char pad58[0x40];
    String_1404CD7B0 tText1;                // 0x098
    char padB0[0x40];
    String_1404CD7B0 tText2;                // 0x0F0
    char pad108[0x80];
    String_1404CD7B0 tText3;                // 0x188
    char pad1A0[0x98];
    String_1404CD7B0 tText4;                // 0x238

    ~Record_1404CD7B0();
};

// The destructor: frees the five strings, then releases the callback.
// 0x00000001404CD7B0
Record_1404CD7B0::~Record_1404CD7B0()
{
}
