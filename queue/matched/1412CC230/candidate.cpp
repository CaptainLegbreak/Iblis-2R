struct sub_00000001412CC230_Stream
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual int Underflow();

    unsigned char aUnknown08[0x30];
    unsigned char** ppNext;
    unsigned char aUnknown40[0x10];
    int* pCount;

    unsigned char* NextChar()
    {
        --*pCount;
        return (*ppNext)++;
    }
};

// 0x00000001412CC230
int sub_00000001412CC230(sub_00000001412CC230_Stream* pStream)
{
    return pStream->Underflow() == -1 ? -1 : *pStream->NextChar();
}
