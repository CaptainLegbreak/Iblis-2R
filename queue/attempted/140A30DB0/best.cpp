struct sub_0000000140A30DB0_Data
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct sub_0000000140A30DB0_Header
{
    unsigned short nType;                   // 0x00
    unsigned char nFlags;                   // 0x02
    int nId;                                // 0x04
};

struct sub_0000000140A30DB0_Message
{
    sub_0000000140A30DB0_Data tData;        // 0x00
    sub_0000000140A30DB0_Header tHeader;    // 0x10
};

// 0x0000000140A60560
void sub_0000000140A60560(void* pQueue, const sub_0000000140A30DB0_Message* pMessage);

// 0x0000000140A30DB0
void sub_0000000140A30DB0(char* pThis, void* pFirst, void* pSecond)
{
    sub_0000000140A30DB0_Message tTemp;
    tTemp.tData.pFirst = pFirst;
    tTemp.tData.pSecond = pSecond;
    tTemp.tHeader.nType = 0x800A;
    tTemp.tHeader.nFlags = 0x80;
    tTemp.tHeader.nId = -1;
    sub_0000000140A30DB0_Message tMessage = tTemp;
    sub_0000000140A60560(pThis + 0x18, &tMessage);
}
