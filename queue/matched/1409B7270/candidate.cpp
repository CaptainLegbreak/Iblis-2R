struct Object_1409C5D00
{
    const void* pVtbl;
    unsigned char pad8[0x18];
    const void* pVtbl2;
};

struct sub_00000001409B7270_Sink
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Add(Object_1409C5D00* pNode) = 0;
};

struct sub_00000001409B7270_Owner
{
    unsigned char pad0[0x10];
    sub_00000001409B7270_Sink* pSink;
};

extern const char g_0000000141679510[]; // 0x0000000141679510
extern const char g_0000000141678D78[]; // 0x0000000141678D78

void sub_00000001409C5D00(Object_1409C5D00* pThis);   // 0x00000001409C5D00
void sub_00000001409C0750(Object_1409C5D00* pNode); // 0x00000001409C0750

// 0x00000001409B7270
void sub_00000001409B7270(sub_00000001409B7270_Owner* pOwner, Object_1409C5D00* pNode)
{
    if (!pNode)
        return;
    sub_00000001409B7270_Sink* pSink = pOwner->pSink;
    pNode->pVtbl = g_0000000141679510;
    pNode->pVtbl2 = g_0000000141678D78;
    sub_00000001409C5D00(pNode);
    sub_00000001409C0750(pNode);
    pSink->Add(pNode);
}
