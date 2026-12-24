// A destructor: frees the owned array, destroys the member at 0x10, then deletes the owned object at 0x08.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Member_14107E820;
void sub_0000000140751D80(Member_14107E820* pThis);   // 0x0000000140751D80
// iblis: differs the other unit declares (char*); this is the member's destructor called on its address

struct Owned_14107E820
{
    virtual ~Owned_14107E820();
};

struct OwnedPtr_14107E820
{
    Owned_14107E820* pOwned;
    ~OwnedPtr_14107E820() { delete pOwned; }
};

struct Array_14107E820
{
    void* pData;                    // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10, negative: storage not owned

    ~Array_14107E820()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Member_14107E820
{
    char aData[0x80];
    ~Member_14107E820() { sub_0000000140751D80(this); }
};

struct Holder_14107E820
{
    Member_14107E820 tMember;       // 0x00
    Array_14107E820 tArray;         // 0x80
};

struct Object_14107E820
{
    void* p00;                      // 0x00
    OwnedPtr_14107E820 tOwned;      // 0x08
    Holder_14107E820 tHolder;       // 0x10

    ~Object_14107E820();
};

// 0x000000014107E820
Object_14107E820::~Object_14107E820()
{
}
