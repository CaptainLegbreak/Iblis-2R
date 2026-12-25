#pragma pack(push, 1)
struct Request_14015BFC0
{
    unsigned char nId;                      // 0x00
    int nValue;                             // 0x01
    char aZero[6];                          // 0x05
    unsigned char bFlag;                    // 0x0B
    unsigned short nLast;                   // 0x0C
};
struct Buffer_14015BFC0
{
    unsigned char nId;                      // 0x00
    unsigned short nSize;                   // 0x01
    char aData[0x200 - 3];                  // 0x03
};
#pragma pack(pop)
void sub_000000014015AA10(const Request_14015BFC0* pRequest, Buffer_14015BFC0* pBuffer);   // 0x000000014015AA10
void sub_0000000140120D50(void* pPacket, int nSize);   // 0x0000000140120D50
extern int g_0000000141D25698;   // 0x0000000141D25698

// Packs request 0x2C for the current id, when there is one, and sends it. False when there is none.
// 0x000000014015B990
bool sub_000000014015B990()
{
    int nValue = g_0000000141D25698;
    if (nValue)
    {
    Request_14015BFC0 tRequest = {};
    tRequest.nId = 0x2C;
    tRequest.nValue = nValue;
    tRequest.bFlag = 1;
    Buffer_14015BFC0 tBuffer;
    sub_000000014015AA10(&tRequest, &tBuffer);
    sub_0000000140120D50(&tBuffer, tBuffer.nSize + 3);
    return true;
    }
    return false;
}
