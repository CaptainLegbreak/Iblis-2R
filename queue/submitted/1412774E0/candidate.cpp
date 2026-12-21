struct Message_1412774E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized() const;
};

struct RepeatedPtr_1412774E0
{
    Message_1412774E0** ppElements;         // 0x00
    int nSize;                              // 0x08
    int nTotal;                             // 0x0C
    void* pArena;                           // 0x10
};

__forceinline bool AllAreInitialized_1412774E0(const RepeatedPtr_1412774E0& t)
{
    for (int i = t.nSize; --i >= 0;)
    {
        if (!t.ppElements[i]->IsInitialized())
            return false;
    }
    return true;
}

struct Object_1412774E0
{
    char unk0x00[0x30];
    RepeatedPtr_1412774E0 tFirst;           // 0x30
    RepeatedPtr_1412774E0 tSecond;          // 0x48
    RepeatedPtr_1412774E0 tThird;           // 0x60
};

// Protobuf IsInitialized: every element of the three repeated message fields must be initialized.
// 0x00000001412774E0
bool sub_00000001412774E0(const Object_1412774E0* pThis)
{
    if (!AllAreInitialized_1412774E0(pThis->tFirst)) return false;
    if (!AllAreInitialized_1412774E0(pThis->tSecond)) return false;
    if (!AllAreInitialized_1412774E0(pThis->tThird)) return false;
    return true;
}
