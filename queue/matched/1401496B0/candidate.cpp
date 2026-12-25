struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401A9400() {}
    StringView_1401A9400(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
class Heap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void free(void* p);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
// An empty button callback: no target, and its storage is freed through the UI heap if one was allocated.
struct MessageOptions_140CC7CC0
{
    unsigned long long n00;                 // 0x00
    unsigned long long n08;                 // 0x08
    void* pBuffer;                          // 0x10
    bool bFlag;                             // 0x18

    MessageOptions_140CC7CC0() : n00(0), n08(0), pBuffer(nullptr), bFlag(true) {}
    ~MessageOptions_140CC7CC0()
    {
        if (pBuffer)
            ((Heap*)((char*)&g_0000000141998D18))->free(pBuffer);
    }
};
void sub_00000001405E6BF0(const char* pszText, void* pButton, MessageOptions_140CC7CC0* pOptions);   // 0x00000001405E6BF0
struct Row
{
    short id;                               // 0x00
    char pad02[0x0A];
    int nRecord;                            // 0x0C
    char pad10[0x08];
    int slot;                               // 0x18
};
extern Row g_00000001418FFAE0[43];   // 0x00000001418FFAE0
extern unsigned short g_0000000141DEBCF4;   // 0x0000000141DEBCF4
extern int g_0000000141DEBCEC;   // 0x0000000141DEBCEC
struct Record14029FB60;
Record14029FB60* sub_0000000140257E10(unsigned char nSlot, int nId);   // 0x0000000140257E10
bool sub_0000000140147A90(unsigned char nUnused);   // 0x0000000140147A90
// iblis: differs the version is put in as a byte here; the callee never reads it
void sub_0000000140120D50(void* pPacket, int nSize);   // 0x0000000140120D50
#pragma pack(push, 1)
struct Packet_1401496B0
{
    unsigned char nId;                      // 0x00
    int nUnitId;                            // 0x01
    int nRecord;                            // 0x05
};
#pragma pack(pop)
inline const Row* FindRow_1401496B0(unsigned short nId)
{
    const Row* pRow = nullptr;
    for (int i = 0; i < 43 && !pRow; ++i)
    {
        if (g_00000001418FFAE0[i].id == static_cast<short>(nId))
            pRow = &g_00000001418FFAE0[static_cast<unsigned int>(i)];
    }
    return pRow;
}

// Asks the server for what the person talked to offers, or says that the data isn't there yet.
// 0x00000001401496B0
bool sub_00000001401496B0(unsigned char nVersion)
{
    const Row* pRow = FindRow_1401496B0(g_0000000141DEBCF4);
    if (pRow && pRow->nRecord && sub_0000000140257E10(nVersion, pRow->nRecord))
    {
        sub_0000000140147A90(nVersion);
        Packet_1401496B0 tPacket;
        tPacket.nId = 0x37;
        tPacket.nUnitId = g_0000000141DEBCEC;
        tPacket.nRecord = pRow->nRecord;
        sub_0000000140120D50(&tPacket, sizeof(tPacket));
    }
    else
    {
        MessageOptions_140CC7CC0 tCallback;
        StringView_1401A9400 tKey("strOk", 5);
        void* pButton = sub_0000000140477D70(&tKey);
        tKey = StringView_1401A9400("DataNotDownloaded", 17);
        void* pText = sub_0000000140477D70(&tKey);
        sub_00000001405E6BF0((const char*)pText, pButton, &tCallback);
    }
    return true;
}
