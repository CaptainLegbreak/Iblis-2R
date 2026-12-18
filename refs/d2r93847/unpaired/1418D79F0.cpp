// 0x00000001418D79F0  protobuf (bgs-sdk 6.3.1 generated code): IsInitialized of a message with one optional message field
// When the field is set (has bit 0 at +0x10), the field's message (+0x18, or the default instance's 0x143BF8C78) must be
// initialized itself (its IsInitialized is virtual slot 4).

class Message
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized() const;                // +0x20
};

class sub_00000001418D79F0_Message
{
public:
    void* pVTable;                                     // +0x00
    void* pUnknownFields;                              // +0x08
    unsigned int nHasBits[2];                          // +0x10
    Message* pField;                                   // +0x18

    const Message& field() const;
    bool IsInitialized() const;
};

extern void* g_0000000143BF8C78;   // 0x0000000143BF8C78

inline const Message& sub_00000001418D79F0_Message::field() const
{
    return pField != nullptr ? *pField : *((const sub_00000001418D79F0_Message*)g_0000000143BF8C78)->pField;
}

// 0x00000001418D79F0
bool sub_00000001418D79F0_Message::IsInitialized() const
{
    if (nHasBits[0] & 1)
    {
        if (!field().IsInitialized())
        {
            return false;
        }
    }
    return true;
}
