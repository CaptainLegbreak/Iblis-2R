struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Device_0000000140137FD0
{
    long long nId;                          // 0x00
    char pad0x08[0xA0];
};

struct Channel_0000000140137FD0
{
    bool bActive;                           // 0x00
    char pad0x01[0x0F];
    long long nDeviceId;                    // 0x10
};

extern Device_0000000140137FD0 g_0000000141D3AA90[4];   // 0x0000000141D3AA90
extern Channel_0000000140137FD0 g_0000000141C2D670[8];   // 0x0000000141C2D670

// A growable byte list; the capacity's top bit marks storage it doesn't own.
struct ByteList_0000000140135F10
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    ByteList_0000000140135F10() : pData(0), nSize(0), nCapacity(0) {}
    ~ByteList_0000000140135F10()
    {
        if (!(nCapacity & 0x8000000000000000ull))
            sub_0000000140B3AC60()->Free(pData);
    }
};

// noalias: the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) void sub_0000000140B3F040(Channel_0000000140137FD0* pChannels, ByteList_0000000140135F10* pList);   // 0x0000000140B3F040
// iblis: differs this unit uses the type it needs of it

static inline long long ChannelDevice_0000000140135F10(char nChannel)
{
    if ((unsigned char)nChannel <= 7)
        return g_0000000141C2D670[nChannel].nDeviceId;
    return -1;
}

static inline unsigned int FindDevice_0000000140135F10(long long nDeviceId)
{
    for (unsigned int i = 0; i < 4; ++i)
    {
        if (g_0000000141D3AA90[i].nId == nDeviceId)
            return i;
    }
    return 0xFFFFFFFF;
}

// Returns the controller channel whose device sits in the given device slot, or 0xFF when none does.
// 0x0000000140135F10
unsigned char sub_0000000140135F10(unsigned int nDevice)
{
    ByteList_0000000140135F10 tChannels;
    unsigned char nResult = 0xFF;
    sub_0000000140B3F040(g_0000000141C2D670, &tChannels);
    for (char* p = tChannels.pData; p != tChannels.pData + tChannels.nSize; ++p)
    {
        char nChannel = *p;
        if (FindDevice_0000000140135F10(ChannelDevice_0000000140135F10(nChannel)) == nDevice)
        {
            nResult = nChannel;
            break;
        }
    }
    return nResult;
}
