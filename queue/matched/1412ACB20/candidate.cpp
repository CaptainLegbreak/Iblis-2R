struct Unk1412ACB20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool IsReady();   // +0x28

    char unk0x08[0xA0 - 0x08];
    char aData[0x10];                       // 0xA0

    char* GetData();
};

// 0x00000001412ACB20
char* Unk1412ACB20::GetData()
{
    if (!IsReady())
        return nullptr;
    return aData;
}
