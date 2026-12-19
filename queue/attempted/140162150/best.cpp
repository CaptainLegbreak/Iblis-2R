struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Device_0000000140162150
{
    long long nId;                          // 0x00
    char pad0x08[0xA0];
};

struct Channel_0000000140162150
{
    bool bActive;                           // 0x00
    char pad0x01[0x0F];
    long long nDeviceId;                    // 0x10
};

extern Device_0000000140162150 g_0000000141E29D10[4];   // 0x0000000141E29D10
extern Channel_0000000140162150 g_0000000141D1C820[8];   // 0x0000000141D1C820

// A growable byte list; the capacity's top bit marks storage it doesn't own.
struct ByteList_0000000140162150
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    ByteList_0000000140162150() : pData(0), nSize(0), nCapacity(0) {}
    ~ByteList_0000000140162150()
    {
        if (!(nCapacity & 0x8000000000000000ull))
            sub_0000000140BB4BD0()->Free(pData);
    }
};

void sub_0000000140BB91D0(Channel_0000000140162150* pChannels, ByteList_0000000140162150* pList);   // 0x0000000140BB91D0

static inline long long ChannelDevice_0000000140162150(char nChannel)
{
    if ((unsigned char)nChannel <= 7)
        return g_0000000141D1C820[nChannel].nDeviceId;
    return -1;
}

static inline unsigned int FindDevice_0000000140162150(long long nDeviceId)
{
    for (unsigned int i = 0; i < 4; ++i)
    {
        if (g_0000000141E29D10[i].nId == nDeviceId)
            return i;
    }
    return 0xFFFFFFFF;
}

// Returns the controller channel whose device sits in the given device slot, or 0xFF when none does.
// 0x0000000140162150
unsigned char sub_0000000140162150(unsigned int nDevice)
{
    ByteList_0000000140162150 tChannels;
    unsigned char nResult = 0xFF;
    sub_0000000140BB91D0(g_0000000141D1C820, &tChannels);
    for (char* p = tChannels.pData; p != tChannels.pData + tChannels.nSize; ++p)
    {
        char nChannel = *p;
        if (FindDevice_0000000140162150(ChannelDevice_0000000140162150(nChannel)) == nDevice)
        {
            nResult = nChannel;
            break;
        }
    }
    return nResult;
}
