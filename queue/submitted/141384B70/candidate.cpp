struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_000000014005D060
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    unsigned long long aBuffer;                 // 0x18
    unsigned long long nBuffer20;               // 0x20

    // 0x000000014005D060
    String_000000014005D060(String_000000014005D060&& other);

    ~String_000000014005D060()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Key_141384B70
{
    int nId;                                    // 0x00
    String_000000014005D060 tName;              // 0x08
    int n30;                                    // 0x30
    unsigned short n34;                         // 0x34

    Key_141384B70(Key_141384B70&& other)
        : nId(other.nId), tName(static_cast<String_000000014005D060&&>(other.tName)), n30(other.n30), n34(other.n34)
    {
    }
};

struct CountMap_141384B70;

struct Owner_141384B70
{
    char pad0[0x378];
    CountMap_141384B70* GetMap() { return (CountMap_141384B70*)((char*)this + 0x378); }
};

struct Object_141384B70
{
    void* pVtbl;                                // 0x00
    Owner_141384B70* pOwner;                    // 0x08
};

void sub_0000000141382790(CountMap_141384B70* pMap);   // 0x0000000141382790
// iblis: differs the same registers; this unit names the structs it points to after what it reads in them
int* sub_0000000141382630(CountMap_141384B70* pMap, Key_141384B70* pKey);   // 0x0000000141382630

// Moves the key into a local, optionally runs 0x141382790 on the owner's count map first, then adds one to the
// key's count (0x141382630 returns the count, inserting it when missing).
// 0x0000000141384B70
void sub_0000000141384B70(Object_141384B70* pThis, Key_141384B70* pKey, const bool* pbFirst)
{
    const bool bFirst = *pbFirst;
    Key_141384B70 tKey(static_cast<Key_141384B70&&>(*pKey));
    if (bFirst)
        sub_0000000141382790(pThis->pOwner->GetMap());
    auto pOwner = pThis->pOwner;
    ++*sub_0000000141382630(pOwner->GetMap(), &tKey);
}
