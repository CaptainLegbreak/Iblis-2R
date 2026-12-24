struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Channel_0000000140137FD0
{
    bool bActive;                           // 0x00
    char pad0x01[0x0F];
    long long nDeviceId;                    // 0x10
};

extern Channel_0000000140137FD0 g_0000000141C2D670[8];   // 0x0000000141C2D670
struct HWND__;
extern HWND__* g_0000000141E37328;   // 0x0000000141E37328

// A growable byte list with room for 8 bytes in place; the flag marks that storage, which is not freed.
struct ByteList_140747B30
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bInPlace : 1;
    char aBuffer[8];
    ByteList_140747B30() : pData(aBuffer), nSize(0), nCapacity(8), bInPlace(1) {}
    ~ByteList_140747B30()
    {
        if (!bInPlace)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

// noalias: the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) void sub_0000000140B3F040(Channel_0000000140137FD0* pChannels, ByteList_140747B30* pList);   // 0x0000000140B3F040
// iblis: differs this unit uses the type it needs of it
void sub_0000000140B3B830(void* hWindow, unsigned int nMessage, unsigned long long wParam, long long lParam, void* pResult);   // 0x0000000140B3B830
// iblis: differs a window procedure (it reads GWLP_USERDATA of its first argument): it keeps all 64 bits of r8 and r9, and this caller passes 64

static inline Channel_0000000140137FD0* Channel_140747B30(unsigned char nChannel)
{
    if (nChannel <= 7)
        return &g_0000000141C2D670[nChannel];
    return nullptr;
}

// When no active controller channel is without a device, takes the device off the first listed channel and
// posts event 0x29 for it.
// 0x0000000140747B30
void sub_0000000140747B30()
{
    for (char i = 0; i < 8; ++i)
    {
        if ((unsigned char)i <= 7 && g_0000000141C2D670[i].bActive && !g_0000000141C2D670[i].nDeviceId)
            return;
    }
    ByteList_140747B30 tChannels;
    sub_0000000140B3F040(g_0000000141C2D670, &tChannels);
    if (tChannels.nSize)
    {
        const int nChannel = tChannels.pData[0];
        if ((unsigned char)nChannel <= 7)
        {
            g_0000000141C2D670[nChannel].nDeviceId = 0;
            sub_0000000140B3B830((void*)g_0000000141E37328, 0x29, nChannel, 0, nullptr);
        }
    }
}
