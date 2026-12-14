struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_1406587F0
{
    char* pData;
    long long nSize;
    long long nCapacity;   // negative: the buffer is not owned
    ~String_1406587F0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Slot_1406587F0
{
    void* pValue;
    bool bSet;                              // 0x08
    ~Slot_1406587F0() { bSet = false; }
};

struct Object_1406587F0
{
    String_1406587F0 tName;                 // 0x000
    char unk0x018[0x220 - 0x18];
    String_1406587F0 tFirst;                // 0x220
    char unk0x238[0x250 - 0x238];
    String_1406587F0 tSecond;               // 0x250
    char unk0x268[0x2A0 - 0x268];
    Slot_1406587F0 aSlots[4];               // 0x2A0
};

// Destroys the object in place: clears its four slots, then frees its owned strings.
// 0x00000001406587F0
void sub_00000001406587F0(Object_1406587F0* pObject)
{
    pObject->~Object_1406587F0();
}
