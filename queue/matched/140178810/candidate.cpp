struct StringView_1401EB9D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401EB9D0() {}
    StringView_1401EB9D0(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50

class Heap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void free(void* p);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

// An empty button callback: no target, and its storage is freed through the UI heap if one was allocated.
struct MessageOptions_140D4BA40
{
    unsigned long long n00;                 // 0x00
    unsigned long long n08;                 // 0x08
    void* pBuffer;                          // 0x10
    bool bFlag;                             // 0x18

    MessageOptions_140D4BA40() : n00(0), n08(0), pBuffer(nullptr), bFlag(true) {}
    ~MessageOptions_140D4BA40()
    {
        if (pBuffer)
            ((Heap*)((char*)&g_0000000141A87F18))->free(pBuffer);
    }
};
void sub_0000000140656520(const char* pszText, void* pButton, MessageOptions_140D4BA40* pOptions);   // 0x0000000140656520

struct Row {short id;char pad[0xA];int data;char pad10[8];int slot;};
extern Row g_00000001419EEB50[43]; // 0x00000001419EEB50
extern unsigned short g_0000000141EDAF64;   // 0x0000000141EDAF64
extern int g_0000000141EDAF5C;   // 0x0000000141EDAF5C

struct Record14029FB60;
Record14029FB60* sub_000000014029FB60(unsigned char nSlot, int nId);   // 0x000000014029FB60
bool sub_00000001401766A0(unsigned char nSlot);   // 0x00000001401766A0
// iblis: differs the slot it ignores is passed here as the byte the caller has
void sub_00000001401488E0(unsigned char nMessage, int nArg, int nUnitId); // 0x00000001401488E0

// Sends the selected row's request (message 0x37) when its data has been downloaded for the slot; otherwise shows
// the "data not downloaded" message box. Always returns true.
// 0x0000000140178810
bool sub_0000000140178810(unsigned char nSlot)
{
    Row* pFound = nullptr;
    for (int i = 0; i < 43 && !pFound; ++i)
        if (g_00000001419EEB50[i].id == (short)g_0000000141EDAF64)
            pFound = &g_00000001419EEB50[i];
    if (pFound && pFound->data && sub_000000014029FB60(nSlot, pFound->data))
    {
        sub_00000001401766A0(nSlot);
        sub_00000001401488E0(0x37, g_0000000141EDAF5C, pFound->data);
        return true;
    }
    StringView_1401EB9D0 tKey;
    MessageOptions_140D4BA40 tCallback;
    tKey = StringView_1401EB9D0("strOk", 5);
    void* pButton = sub_00000001404C3C50(&tKey);
    tKey = StringView_1401EB9D0("DataNotDownloaded", 0x11);
    void* pText = sub_00000001404C3C50(&tKey);
    sub_0000000140656520((const char*)pText, pButton, &tCallback);
    return true;
}
