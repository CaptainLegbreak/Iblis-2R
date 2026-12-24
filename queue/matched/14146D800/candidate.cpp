struct SharedPtr_1404D9940;
// 0x000000014146D800  lane 2r-djd1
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

void sub_00000001404D9940(SharedPtr_1404D9940* pFirst, SharedPtr_1404D9940* pLast);   // 0x00000001404D9940

struct Entry_14146D800
{
    void* p00;
    void* p08;
};

struct Array_14146D800
{
    Entry_14146D800* pData;                     // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_14146D800()
    {
        sub_00000001404D9940(reinterpret_cast<SharedPtr_1404D9940*>(pData), reinterpret_cast<SharedPtr_1404D9940*>(pData + nCount));
        if (!bNotOwned)
        {
            Entry_14146D800* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
            pData = nullptr;
        }
    }
};

struct Member_14146D800
{
    ~Member_14146D800();   // 0x00000001412B8BE0
    char aData[0x88];
};

struct Object_14146D800
{
    void* p00;                                  // 0x00
    Member_14146D800 tMember;                   // 0x08
    Array_14146D800 tArray;                     // 0x90
    ~Object_14146D800();
};

// 0x000000014146D800
Object_14146D800::~Object_14146D800()
{
}
