struct sub_0000000140A30BC0_Data
{
    void* aValues[2];                       // 0x00
};

struct sub_0000000140A30BC0_Header
{
    unsigned char nType;                    // 0x00
    unsigned char nArg1;                    // 0x01
    unsigned char nArg2;                    // 0x02
    int nId;                                // 0x04
};

struct sub_0000000140A30BC0_Message
{
    sub_0000000140A30BC0_Data tData;            // 0x00
    sub_0000000140A30BC0_Header tHeader;        // 0x10
};

void sub_0000000140A60560(void* pQueue, const sub_0000000140A30BC0_Message* pMessage);   // 0x0000000140A60560

// 0x0000000140A30BC0
void sub_0000000140A30BC0(char* pThis, void* pValue, unsigned char nArg1, unsigned char nArg2)
{
    sub_0000000140A30BC0_Message tMessage;
    tMessage.tData.aValues[0] = pValue;
    tMessage.tData.aValues[1] = nullptr;
    tMessage.tHeader.nType = 2;
    tMessage.tHeader.nArg1 = nArg1;
    tMessage.tHeader.nArg2 = nArg2;
    tMessage.tHeader.nId = -1;
    sub_0000000140A60560(pThis + 0x18, &tMessage);
}
