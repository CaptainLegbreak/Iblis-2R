struct sub_00000001409DAF30_Payload
{
    int aValues[5];
};

struct sub_00000001409DAF30_Command
{
    int nType;
    int nSize;
    sub_00000001409DAF30_Payload payload;
};

struct sub_00000001409DAF30_Object
{
    unsigned char aUnknown00[0x20];
    unsigned char aBuffer[8];
};

struct Arena_1409C7D30
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};

// 0x00000001409DAF30
void sub_00000001409DAF30(sub_00000001409DAF30_Object* pObject, const sub_00000001409DAF30_Payload* pPayload)
{
    sub_00000001409DAF30_Command* pCommand = static_cast<sub_00000001409DAF30_Command*>(((Arena_1409C7D30*)(pObject->aBuffer))->Allocate(0x20, 8));
    pCommand->nType = 0x26;
    pCommand->nSize = 0x20;
    pCommand->payload = *pPayload;
}
