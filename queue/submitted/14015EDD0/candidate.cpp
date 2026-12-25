extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();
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
extern int g_0000000141D25690;   // 0x0000000141D25690
inline void SendId_14015EDD0(int nValue)
{
    Request_14015BFC0 tRequest = {};
    tRequest.nId = 0x2C;
    tRequest.nValue = nValue;
    tRequest.bFlag = 1;
    Buffer_14015BFC0 tBuffer;
    sub_000000014015AA10(&tRequest, &tBuffer);
    sub_0000000140120D50(&tBuffer, tBuffer.nSize + 3);
}
void SOUNDINST_PlaySound(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
void sub_000000014015F090();   // 0x000000014015F090
extern unsigned int g_0000000141DEBE30;   // 0x0000000141DEBE30
extern bool g_0000000141D256F0;   // 0x0000000141D256F0

// Clicks, notes the time and sends request 0x2C for the waiting id.
// 0x000000014015EDD0
bool sub_000000014015EDD0()
{
    SOUNDINST_PlaySound(2, nullptr, nullptr, nullptr, false);
    sub_000000014015F090();
    g_0000000141DEBE30 = GetTickCount();
    int nValue = g_0000000141D25690;
    if (nValue)
    {
        g_0000000141D256F0 = false;
        SendId_14015EDD0(nValue);
    }
    return true;
}
