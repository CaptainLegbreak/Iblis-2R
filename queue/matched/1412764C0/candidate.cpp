class Message_1412764C0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized() const;
};

struct Parent_1412764C0
{
    void* pVtbl;                            // 0x00
    char pad08[0x08];
    volatile unsigned int nHasBits;         // 0x10
    int nCachedSize;                        // 0x14
    Message_1412764C0* pField1;             // 0x18
    Message_1412764C0* pField2;             // 0x20
    char pad28[0x08];
    Message_1412764C0* pField5;             // 0x30
    char pad38[0x10];
    Message_1412764C0* pField8;             // 0x48

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};
extern Parent_1412764C0* g_0000000141E10278;   // 0x0000000141E10278

// Protobuf IsInitialized: the required message field 1 must be set and initialized; the optional message fields at
// has-bits 1, 4 and 7 must be initialized when set.
// 0x00000001412764C0
bool sub_00000001412764C0(const Parent_1412764C0* pThis)
{
    if ((pThis->nHasBits & 0x00000001) != 0x00000001)
        return false;
    if (!(pThis->pField1 != nullptr ? *pThis->pField1 : *g_0000000141E10278->pField1).IsInitialized())
        return false;
    if (pThis->HasBit(1))
    {
        if (!(pThis->pField2 != nullptr ? *pThis->pField2 : *g_0000000141E10278->pField2).IsInitialized())
            return false;
    }
    if (pThis->HasBit(4))
    {
        if (!(pThis->pField5 != nullptr ? *pThis->pField5 : *g_0000000141E10278->pField5).IsInitialized())
            return false;
    }
    if (pThis->HasBit(7))
    {
        if (!(pThis->pField8 != nullptr ? *pThis->pField8 : *g_0000000141E10278->pField8).IsInitialized())
            return false;
    }
    return true;
}
