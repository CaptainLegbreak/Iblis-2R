struct sub_0000000140A4C260_Payload
{
    int aValues[5];
};

struct sub_0000000140A4C260_Command
{
    int nType;
    int nSize;
    sub_0000000140A4C260_Payload payload;
};

struct sub_0000000140A4C260_Object
{
    unsigned char aUnknown00[0x40];
    unsigned char aBuffer[8];
};

struct Arena_140A3AA20
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20
};

// 0x0000000140A4C260
void sub_0000000140A4C260(sub_0000000140A4C260_Object* pObject, const sub_0000000140A4C260_Payload* pPayload)
{
    sub_0000000140A4C260_Command* pCommand = static_cast<sub_0000000140A4C260_Command*>(((Arena_140A3AA20*)(pObject->aBuffer))->Allocate(0x20, 8));
    pCommand->nType = 0x26;
    pCommand->nSize = 0x20;
    pCommand->payload = *pPayload;
}
