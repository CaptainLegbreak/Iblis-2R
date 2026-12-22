// A destructor: frees the owned array, destroys the member at 0x10, then deletes the owned object at 0x08.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Member_141102BE0;
void sub_00000001407C28C0(Member_141102BE0* pThis);   // 0x00000001407C28C0
// iblis: differs the other unit declares (char*); this is the member's destructor called on its address

struct Owned_141102BE0
{
    virtual ~Owned_141102BE0();
};

struct OwnedPtr_141102BE0
{
    Owned_141102BE0* pOwned;
    ~OwnedPtr_141102BE0() { delete pOwned; }
};

struct Array_141102BE0
{
    void* pData;                    // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10, negative: storage not owned

    ~Array_141102BE0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Member_141102BE0
{
    char aData[0x80];
    ~Member_141102BE0() { sub_00000001407C28C0(this); }
};

struct Holder_141102BE0
{
    Member_141102BE0 tMember;       // 0x00
    Array_141102BE0 tArray;         // 0x80
};

struct Object_141102BE0
{
    void* p00;                      // 0x00
    OwnedPtr_141102BE0 tOwned;      // 0x08
    Holder_141102BE0 tHolder;       // 0x10

    ~Object_141102BE0();
};

// 0x0000000141102BE0
Object_141102BE0::~Object_141102BE0()
{
}
