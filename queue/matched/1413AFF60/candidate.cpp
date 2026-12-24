struct sub_00000001413AFF60_Stream
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual unsigned short Underflow();

    void* pUnknown08;
    unsigned short* pNext;
};

// 0x00000001413AFF60
unsigned short sub_00000001413AFF60(sub_00000001413AFF60_Stream* pStream)
{
    if (pStream->Underflow() == 0xFFFF)
    {
        return 0xFFFF;
    }
    return *pStream->pNext++;
}
