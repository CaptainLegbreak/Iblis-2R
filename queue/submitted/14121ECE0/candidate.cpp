struct IPart_14121ECE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsReady();
};

struct Defaults_14121ECE0
{
    char pad00[0x18];
    IPart_14121ECE0* pFirst;    // +0x18
    IPart_14121ECE0* pSecond;   // +0x20
};

extern Defaults_14121ECE0* g_0000000141E0FF48;   // 0x0000000141E0FF48

struct Object_14121ECE0
{
    char pad00[0x10];
    unsigned int nFlags;          // +0x10: bit 0 first part set, bit 1 second part set
    IPart_14121ECE0* pFirst;      // +0x18
    IPart_14121ECE0* pSecond;     // +0x20

    bool HasSecond() const { return (nFlags >> 1) & 1; }
    IPart_14121ECE0* GetFirst() const { return pFirst ? pFirst : g_0000000141E0FF48->pFirst; }
    IPart_14121ECE0* GetSecond() const { return pSecond ? pSecond : g_0000000141E0FF48->pSecond; }
};

// 0x000000014121ECE0
bool sub_000000014121ECE0(Object_14121ECE0* pObject)
{
    if (!(pObject->nFlags & 2))
        return false;
    if ((pObject->nFlags & 1) && !pObject->GetFirst()->IsReady())
        return false;
    if (pObject->HasSecond() && !pObject->GetSecond()->IsReady())
        return false;
    return true;
}
