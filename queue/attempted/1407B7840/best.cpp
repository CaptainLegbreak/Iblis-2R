struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Channel_00000001401643F0
{
    bool bActive;                           // 0x00
    char pad0x01[0x0F];
    long long nDeviceId;                    // 0x10
};

extern Channel_00000001401643F0 g_0000000141D1C820[8];   // 0x0000000141D1C820
extern void* g_0000000141F26598;   // 0x0000000141F26598

// A growable byte list with room for 8 bytes in place; the capacity's top bit marks storage it doesn't own.
struct ByteList_1407B7840
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[8];
    ByteList_1407B7840() : pData(aBuffer), nSize(0), nCapacity(0x8000000000000008ull) {}
    ~ByteList_1407B7840()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

// noalias: the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) void sub_0000000140BB91D0(Channel_00000001401643F0* pChannels, ByteList_1407B7840* pList);   // 0x0000000140BB91D0
// iblis: differs this unit uses the type it needs of it
void sub_0000000140BB57A0(void* pSystem, int nType, int nEvent, int nFlags, void* pData);   // 0x0000000140BB57A0

static inline Channel_00000001401643F0* Channel_1407B7840(unsigned char nChannel)
{
    if (nChannel <= 7)
        return &g_0000000141D1C820[nChannel];
    return nullptr;
}

// When no active controller channel is without a device, takes the device off the first listed channel and
// posts event 0x29 for it.
// 0x00000001407B7840
void sub_00000001407B7840()
{
    for (char i = 0; i < 8; ++i)
    {
        if ((unsigned char)i <= 7 && g_0000000141D1C820[i].bActive && !g_0000000141D1C820[i].nDeviceId)
            return;
    }
    ByteList_1407B7840 tChannels;
    sub_0000000140BB91D0(g_0000000141D1C820, &tChannels);
    if (tChannels.nSize)
    {
        long long nChannel = tChannels.pData[0];
        if ((unsigned char)nChannel <= 7)
        {
            g_0000000141D1C820[nChannel].nDeviceId = 0;
            sub_0000000140BB57A0(g_0000000141F26598, 0x29, nChannel, 0, nullptr);
        }
    }
}
