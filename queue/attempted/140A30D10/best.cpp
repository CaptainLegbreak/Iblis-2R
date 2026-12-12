struct sub_0000000140A30D10_Data
{
    void* aValues[2];                       // 0x00
};

struct sub_0000000140A30D10_Header
{
    unsigned short nType;                   // 0x00
    unsigned char nFlags;                   // 0x02
    int nId;                                // 0x04
};

struct sub_0000000140A30D10_Message
{
    sub_0000000140A30D10_Data tData;        // 0x00
    sub_0000000140A30D10_Header tHeader;    // 0x10
};

// 0x0000000140A60560
void sub_0000000140A60560(void* pQueue, const sub_0000000140A30D10_Message* pMessage);

// 0x0000000140A30D10
void sub_0000000140A30D10(char* pThis, void* pFirst, void* pSecond)
{
    sub_0000000140A30D10_Data tData;
    tData.aValues[0] = pFirst;
    tData.aValues[1] = pSecond;
    sub_0000000140A30D10_Header tHeader;
    tHeader.nType = 0x800C;
    tHeader.nFlags = 0x80;
    tHeader.nId = -1;
    sub_0000000140A30D10_Message tMessage;
    tMessage.tData = tData;
    tMessage.tHeader = tHeader;
    sub_0000000140A60560(pThis + 0x18, &tMessage);
}
