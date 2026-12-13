struct sub_0000000140A29E80_Node
{
    const void* pVtbl;
    unsigned char pad8[0x18];
    const void* pVtbl2;
};

struct sub_0000000140A29E80_Sink
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Add(sub_0000000140A29E80_Node* pNode) = 0;
};

struct sub_0000000140A29E80_Owner
{
    unsigned char pad0[0x10];
    sub_0000000140A29E80_Sink* pSink;
};

extern const char g_0000000141766740[]; // 0x0000000141766740
extern const char g_0000000141765F88[]; // 0x0000000141765F88

void sub_0000000140A389F0(sub_0000000140A29E80_Node* pNode); // 0x0000000140A389F0
void sub_0000000140A333B0(sub_0000000140A29E80_Node* pNode); // 0x0000000140A333B0

// 0x0000000140A29E80
void sub_0000000140A29E80(sub_0000000140A29E80_Owner* pOwner, sub_0000000140A29E80_Node* pNode)
{
    if (!pNode)
        return;
    sub_0000000140A29E80_Sink* pSink = pOwner->pSink;
    pNode->pVtbl = g_0000000141766740;
    pNode->pVtbl2 = g_0000000141765F88;
    sub_0000000140A389F0(pNode);
    sub_0000000140A333B0(pNode);
    pSink->Add(pNode);
}
