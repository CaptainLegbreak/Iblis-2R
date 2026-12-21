struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

inline void FreeBuffer(Buffer& buffer)
{
    if (buffer.nCapacity >= 0)
    {
        void* pMemory = buffer.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

struct sub_0000000140069E80_Slot
{
    unsigned long long nTagged;             // 0x00
};

struct Entry_00000001415D4420
{
    sub_0000000140069E80_Slot slot;         // 0x00: released by sub_140069E80
    char aRest[0x20];
};

void sub_0000000140069E80(sub_0000000140069E80_Slot* pSlot);   // 0x0000000140069E80
void sub_0000000140C84290(void* pObject);   // 0x0000000140C84290

struct ManagerMember_140C84290
{
    char aData[0x3E70];
};

struct Manager_C84210
{
    Manager_C84210();                       // 0x0000000140C857A0

    ~Manager_C84210()
    {
        if (bHasEngine)
            FreeBuffer(tEngine);
        bHasEngine = false;
        Entry_00000001415D4420* pEntry = tEntries + 0x2B;
        for (unsigned long long n = 0x2B; n != 0; --n)
            sub_0000000140069E80(&(--pEntry)->slot);
        sub_0000000140C84290(&tManager);
        b60 = false;
        b50 = false;
        b40 = false;
    }

    char aPad0[0x40];                        // 0x00
    bool b40;                                // 0x40
    char aPad40[0xF];                        // 0x41
    bool b50;                                // 0x50
    char aPad50[0xF];                        // 0x51
    bool b60;                                // 0x60
    char aPad60[0x7];                        // 0x61
    ManagerMember_140C84290 tManager;        // 0x68
    Entry_00000001415D4420 tEntries[0x2B];   // 0x3ED8
    char aPad4590[8];                        // 0x4590
    Buffer tEngine;                          // 0x4598
    char aPad45B0[0x100];                    // 0x45B0
    bool bHasEngine;                         // 0x46B0
    char aPad46B1[7];                        // 0x46B1
};

// 0x0000000140C84210
Manager_C84210* sub_0000000140C84210()
{
    static Manager_C84210 s_tObject;
    return &s_tObject;
}
