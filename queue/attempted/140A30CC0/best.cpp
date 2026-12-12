struct sub_0000000140A30CC0_Data
{
    void* aValues[2];                       // 0x00
};

struct sub_0000000140A30CC0_Header
{
    unsigned short nType;                   // 0x00
    unsigned char nFlags;                   // 0x02
    int nId;                                // 0x04
};

struct sub_0000000140A30CC0_Message
{
    sub_0000000140A30CC0_Data tData;            // 0x00
    sub_0000000140A30CC0_Header tHeader;        // 0x10
};

void sub_0000000140A60560(void* pQueue, const sub_0000000140A30CC0_Message* pMessage);   // 0x0000000140A60560

// 0x0000000140A30CC0
void sub_0000000140A30CC0(char* pThis, void* pValue)
{
    sub_0000000140A30CC0_Data tData;
    tData.aValues[0] = pValue;
    tData.aValues[1] = nullptr;
    sub_0000000140A30CC0_Header tHeader;
    tHeader.nType = 0x8003;
    tHeader.nFlags = 0x80;
    tHeader.nId = -1;
    sub_0000000140A30CC0_Message tMessage;
    tMessage.tData = tData;
    tMessage.tHeader = tHeader;
    sub_0000000140A60560(pThis + 0x18, &tMessage);
}
