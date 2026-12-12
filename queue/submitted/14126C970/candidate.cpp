struct Message_14126C970
{
    virtual void Vfunc0();
    virtual void Vfunc1();
    virtual void Vfunc2();
    virtual void Vfunc3();
    virtual bool IsInitialized() const;
};

struct Defaults_14126C970
{
    char pad0[0x18];                    // 0x00
    Message_14126C970* pDefaultChild;   // 0x18
};

extern Defaults_14126C970* g_0000000141E10238;   // 0x0000000141E10238

struct Parent_14126C970
{
    char pad0[0x10];                // 0x00
    unsigned int nHasBits;          // 0x10
    Message_14126C970* pChild;      // 0x18

    const Message_14126C970* GetChild() const
    {
        const Message_14126C970* p = pChild;
        return p != nullptr ? p : g_0000000141E10238->pDefaultChild;
    }
};

// 0x000000014126C970
bool sub_000000014126C970(const Parent_14126C970* pThis)
{
    if ((pThis->nHasBits & 0x0f) != 0x0f)
        return false;
    if (pThis->nHasBits & 1)
    {
        if (!pThis->GetChild()->IsInitialized())
            return false;
    }
    return true;
}
