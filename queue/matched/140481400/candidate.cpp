struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct TaggedSlot14007E4D0;
void sub_000000014007E4D0(TaggedSlot14007E4D0* pSlot);   // 0x000000014007E4D0

// A callback member; its storage is released by 0x14007E4D0.
struct Callback_140481400
{
    unsigned long long nTagged;
    char pad8[0x20];

    ~Callback_140481400()
    {
        sub_000000014007E4D0((TaggedSlot14007E4D0*)this);
    }
};

// A string with inline storage; the characters are freed only when the capacity is not negative.
struct String_140481400
{
    char* pData;                            // +0x00
    unsigned long long nSize;               // +0x08
    long long nCapacity;                    // +0x10

    ~String_140481400()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Record_140481400
{
    char pad00[0x18];
    Callback_140481400 tCallback;           // 0x018
    String_140481400 tName;                 // 0x040
    char pad58[0x40];
    String_140481400 tText1;                // 0x098
    char padB0[0x40];
    String_140481400 tText2;                // 0x0F0
    char pad108[0x80];
    String_140481400 tText3;                // 0x188
    char pad1A0[0x98];
    String_140481400 tText4;                // 0x238

    ~Record_140481400();
};

// The destructor: frees the five strings, then releases the callback.
// 0x0000000140481400
Record_140481400::~Record_140481400()
{
}
