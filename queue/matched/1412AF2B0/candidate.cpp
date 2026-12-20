struct Message_1412AF2B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized() const;
};

struct Owner_1412AF2B0
{
    void* pVtbl;
    char pad08[0x10 - 0x08];
    unsigned int aHasBits[2];               // 0x10
    Message_1412AF2B0* pChild;              // 0x18
    Message_1412AF2B0** pItems;             // 0x20
    int nItems;                             // 0x28

    bool has_child() const { return (aHasBits[0] & 0x1u) != 0; }
    const Message_1412AF2B0& child() const;
};

extern Owner_1412AF2B0* g_0000000141E104D0;   // 0x0000000141E104D0
// iblis: differs the same default message instance; this unit reads its fields, the other units only delete it through its base view

inline const Message_1412AF2B0& Owner_1412AF2B0::child() const
{
    return pChild != 0 ? *pChild : *g_0000000141E104D0->pChild;
}

// Protobuf IsInitialized: the optional child (when set) and every repeated item must be initialized.
// 0x00000001412AF2B0
bool sub_00000001412AF2B0(const Owner_1412AF2B0* pThis)
{
    if (pThis->has_child())
    {
        if (!pThis->child().IsInitialized())
            return false;
    }
    for (int i = pThis->nItems; --i >= 0; )
    {
        if (!pThis->pItems[i]->IsInitialized())
            return false;
    }
    return true;
}
