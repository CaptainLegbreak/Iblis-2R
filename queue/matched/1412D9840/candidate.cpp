struct Unk1412D9840Sink
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Write(unsigned __int64 nCode, const char* pData);
};

struct Unk1412D9840Owner
{
    char unk0x00[0x48];
    Unk1412D9840Sink tSink;                 // 0x48
};

struct Unk1412D9840
{
    char unk0x00[0x08];
    Unk1412D9840Owner* pOwner;              // 0x08
};

// 0x00000001412D9840
void sub_00000001412D9840(Unk1412D9840* pThis)
{
    pThis->pOwner->tSink.Write(0x600000009, "[INTERNAL] Failed to start session with D2R-Services [Connection Failed]");
}
