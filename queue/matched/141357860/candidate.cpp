struct sub_0000000141357860_Stream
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

// 0x0000000141357860
int sub_0000000141357860(sub_0000000141357860_Stream* pStream)
{
    return pStream->Underflow() == -1 ? -1 : *pStream->NextChar();
}
