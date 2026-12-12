struct sub_0000000140A4DC20_Payload
{
    int aValues[5];
};

struct sub_0000000140A4DC20_Command
{
    int nType;
    int nSize;
    sub_0000000140A4DC20_Payload payload;
};

struct sub_0000000140A4DC20_Object
{
    unsigned char aUnknown00[0x20];
    unsigned char aBuffer[8];
};

void* sub_0000000140A3AA20(void* pBuffer, unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20

// 0x0000000140A4DC20
void sub_0000000140A4DC20(sub_0000000140A4DC20_Object* pObject, const sub_0000000140A4DC20_Payload* pPayload)
{
    sub_0000000140A4DC20_Command* pCommand = static_cast<sub_0000000140A4DC20_Command*>(sub_0000000140A3AA20(pObject->aBuffer, 0x20, 8));
    pCommand->nType = 0x26;
    pCommand->nSize = 0x20;
    pCommand->payload = *pPayload;
}
