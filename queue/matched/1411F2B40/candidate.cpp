struct Message_1411F2B40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized() const;
};

struct RepeatedPtr_1411F2B40
{
    Message_1411F2B40** ppElements;         // 0x00
    int nSize;                              // 0x08
    int nTotal;                             // 0x0C
    void* pArena;                           // 0x10
};

__forceinline bool AllAreInitialized_1411F2B40(const RepeatedPtr_1411F2B40& t)
{
    for (int i = t.nSize; --i >= 0;)
    {
        if (!t.ppElements[i]->IsInitialized())
            return false;
    }
    return true;
}

struct Object_1411F2B40
{
    char unk0x00[0x30];
    RepeatedPtr_1411F2B40 tFirst;           // 0x30
    RepeatedPtr_1411F2B40 tSecond;          // 0x48
    RepeatedPtr_1411F2B40 tThird;           // 0x60
};

// Protobuf IsInitialized: every element of the three repeated message fields must be initialized.
// 0x00000001411F2B40
bool sub_00000001411F2B40(const Object_1411F2B40* pThis)
{
    if (!AllAreInitialized_1411F2B40(pThis->tFirst)) return false;
    if (!AllAreInitialized_1411F2B40(pThis->tSecond)) return false;
    if (!AllAreInitialized_1411F2B40(pThis->tThird)) return false;
    return true;
}
