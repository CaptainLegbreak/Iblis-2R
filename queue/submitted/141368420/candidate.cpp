extern char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Unk141368420Sink
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Write(unsigned __int64 nCode, const char* pData);
};

struct Unk141368420Owner
{
    char unk0x00[0x48];
    Unk141368420Sink tSink;                 // 0x48
};

struct Unk141368420
{
    char unk0x00[0x08];
    Unk141368420Owner* pOwner;              // 0x08
};

// 0x0000000141368420
void sub_0000000141368420(Unk141368420* pThis)
{
    pThis->pOwner->tSink.Write(0x600000009, g_00000001415F6C40);
}
