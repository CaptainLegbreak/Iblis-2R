struct IHandler_141299BA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsReady();
};

struct Owner_141299BA0
{
    char unk0x00[0x30];
    IHandler_141299BA0* pHandler;           // 0x30
};

struct Node_141299BA0
{
    char unk0x00[0x10];
    unsigned int nFlags;                    // 0x10
    char unk0x14[0x30 - 0x14];
    IHandler_141299BA0* pHandler;           // 0x30

    bool HasFlag(int nFlag) const { return (nFlags >> nFlag) & 1; }
    IHandler_141299BA0* GetHandler() const;
};

extern Owner_141299BA0* g_0000000141E10418;   // 0x0000000141E10418

inline IHandler_141299BA0* Node_141299BA0::GetHandler() const
{
    return pHandler ? pHandler : g_0000000141E10418->pHandler;
}

// 0x0000000141299BA0
bool sub_0000000141299BA0(Node_141299BA0* pNode)
{
    return (pNode->nFlags & 0x40) && (!pNode->HasFlag(6) || pNode->GetHandler()->IsReady());
}
