struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_000000014005D040
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    unsigned long long aBuffer;                 // 0x18
    unsigned long long nBuffer20;               // 0x20

    // 0x000000014005D040
    String_000000014005D040(String_000000014005D040&& other);

    ~String_000000014005D040()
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
    int nId;                                    // 0x00
    String_000000014005D040 tName;              // 0x08
    int n30;                                    // 0x30
    unsigned short n34;                         // 0x34

    Key_1412F6380(Key_1412F6380&& other)
        : nId(other.nId), tName(static_cast<String_000000014005D040&&>(other.tName)), n30(other.n30), n34(other.n34)
    {
    }
};

struct CountMap_1412F6380;

struct Owner_1412F6380
{
    char pad0[0x380];
    CountMap_1412F6380* GetMap() { return (CountMap_1412F6380*)((char*)this + 0x380); }
};

struct Object_1412F6380
{
    void* pVtbl;                                // 0x00
    Owner_1412F6380* pOwner;                    // 0x08
};

void sub_00000001412F3F40(CountMap_1412F6380* pMap);   // 0x00000001412F3F40
// iblis: differs the same registers; this unit names the structs it points to after what it reads in them
int* sub_00000001412F3DE0(CountMap_1412F6380* pMap, Key_1412F6380* pKey);   // 0x00000001412F3DE0

// Moves the key into a local, optionally runs 0x1412F3F40 on the owner's count map first, then adds one to the
// key's count (0x1412F3DE0 returns the count, inserting it when missing).
// 0x00000001412F6380
void sub_00000001412F6380(Object_1412F6380* pThis, Key_1412F6380* pKey, const bool* pbFirst)
{
    const bool bFirst = *pbFirst;
    Key_1412F6380 tKey(static_cast<Key_1412F6380&&>(*pKey));
    if (bFirst)
        sub_00000001412F3F40(pThis->pOwner->GetMap());
    auto pOwner = pThis->pOwner;
    ++*sub_00000001412F3DE0(pOwner->GetMap(), &tKey);
}
