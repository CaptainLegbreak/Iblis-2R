struct SharedPtr_140548190;
// 0x00000001414FBE30  lane 2r-djd1
// Destructor: destroys the 0x10-byte entries of the array at +0x90 and frees its storage unless the array does not
// own it (the top bit of the capacity word), then destroys the member at +0x08.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_0000000140548190(SharedPtr_140548190* pFirst, SharedPtr_140548190* pLast);   // 0x0000000140548190

struct Entry_1414FBE30
{
    void* p00;
    void* p08;
};

struct Array_1414FBE30
{
    Entry_1414FBE30* pData;                     // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_1414FBE30()
    {
        sub_0000000140548190(reinterpret_cast<SharedPtr_140548190*>(pData), reinterpret_cast<SharedPtr_140548190*>(pData + nCount));
        if (!bNotOwned)
        {
            Entry_1414FBE30* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
            pData = nullptr;
        }
    }
};

struct Member_1414FBE30
{
    ~Member_1414FBE30();   // 0x000000014133F6A0
    char aData[0x88];
};

struct Object_1414FBE30
{
    void* p00;                                  // 0x00
    Member_1414FBE30 tMember;                   // 0x08
    Array_1414FBE30 tArray;                     // 0x90
    ~Object_1414FBE30();
};

// 0x00000001414FBE30
Object_1414FBE30::~Object_1414FBE30()
{
}
