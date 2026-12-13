struct sub_000000014143EDF0_Stream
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

// 0x000000014143EDF0
unsigned short sub_000000014143EDF0(sub_000000014143EDF0_Stream* pStream)
{
    if (pStream->Underflow() == 0xFFFF)
    {
        return 0xFFFF;
    }
    return *pStream->pNext++;
}
