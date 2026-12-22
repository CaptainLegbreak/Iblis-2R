struct Message_1411A67E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized() const;
};

struct RepeatedPtr_1411A67E0
{
    Message_1411A67E0** ppElements;         // 0x00
    int nSize;                              // 0x08
    int nTotal;                             // 0x0C
    void* pArena;                           // 0x10
};

__forceinline bool AllAreInitialized_1411A67E0(const RepeatedPtr_1411A67E0& t)
{
    for (int i = t.nSize; --i >= 0;)
    {
        if (!t.ppElements[i]->IsInitialized())
            return false;
    }
    return true;
}

struct Object_1411A67E0
{
    void* pVtbl;                            // 0x00
    char pad08[0x08];
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    Message_1411A67E0* pField1;             // 0x18
    char pad20[0x48 - 0x20];
    RepeatedPtr_1411A67E0 tFirst;           // 0x48
    RepeatedPtr_1411A67E0 tSecond;          // 0x60
    char pad78[0x88 - 0x78];
    Message_1411A67E0* pChoice;             // 0x88  oneof member
    int nChoiceCase;                        // 0x90
};
extern Object_1411A67E0* g_0000000141E0F9E0;   // 0x0000000141E0F9E0

// Protobuf IsInitialized: optional message field 1, two repeated message fields, and the oneof message case 110.
// 0x00000001411A67E0
bool sub_00000001411A67E0(const Object_1411A67E0* pThis)
{
    if ((pThis->nHasBits & 1) != 0)
    {
        if (!(pThis->pField1 != nullptr ? *pThis->pField1 : *g_0000000141E0F9E0->pField1).IsInitialized())
            return false;
    }
    if (!AllAreInitialized_1411A67E0(pThis->tFirst)) return false;
    if (!AllAreInitialized_1411A67E0(pThis->tSecond)) return false;
    if (pThis->nChoiceCase == 110)
    {
        if (!pThis->pChoice->IsInitialized())
            return false;
    }
    return true;
}
