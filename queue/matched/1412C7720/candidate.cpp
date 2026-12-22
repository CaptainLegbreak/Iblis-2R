struct FrameHeader_1412CB640
{
    bool bFin;                          // 0x00
    bool bRsv1;                         // 0x01
    bool bRsv2;                         // 0x02
    bool bRsv3;                         // 0x03
    unsigned char nOpcode;              // 0x04
    bool bMasked;                       // 0x05
    unsigned int nMaskKey;              // 0x08
    unsigned long long nPayloadLength;  // 0x10
};

// The original's header local has no /GS cookie, so its type was not a GS buffer (a pointer-free aggregate over
// 8 bytes); this wrapper with a pointer member reproduces that without changing the layout.
struct FrameHeaderLocal_1412C7720
{
    union
    {
        FrameHeader_1412CB640 tHeader;
        const void* apUnused[3];
    };
};

bool sub_00000001412CB640(const FrameHeader_1412CB640* pHeader, const void* pPayload, unsigned long long nPayloadSize, unsigned char* pOut, unsigned long long nOutSize);   // 0x00000001412CB640

struct Buffer_140644B90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};

extern "C" void* memcpy(void*, const void*, unsigned long long);
void sub_0000000140644B90(Buffer_140644B90* pThis, unsigned long long nSize);   // 0x0000000140644B90

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Element_000000014009A570;
struct Deque_000000014009A570;
Element_000000014009A570* sub_000000014009A6D0(Deque_000000014009A570* pThis);   // 0x000000014009A6D0
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_1412C7720
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                               // 0x18

    String_1412C7720(const char* pText, unsigned long long nLength) { sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    String_1412C7720(const String_1412C7720& t) { sub_000000014005CDA0((String_140035890*)this, t.pData, t.nSize); }
    ~String_1412C7720()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct Clock_1412C7720
{
    long long nValue;

    Clock_1412C7720() : nValue(0) {}
    Clock_1412C7720(const Clock_1412C7720& t) : nValue(t.nValue) {}
};
// non-original: by value, which decides the registers of the two times
__forceinline bool Less(Clock_1412C7720 a, Clock_1412C7720 b) { return a.nValue < b.nValue; }
struct TransferTarget_1412C7720
{
    virtual void* Destroy(unsigned int nFlags);
    virtual int Invoke(void* const& pData, const unsigned long long& nSize);
};
struct ClockTarget_1412C7720
{
    virtual void* Destroy(unsigned int nFlags);
    virtual Clock_1412C7720 Invoke();
};
// blz::function: bit 0 set means that the slot holds a heap pointer
template <class Target> struct Function_1412C7720
{
    unsigned long long nValue;                      // 0x00
    unsigned long long aInline[4];                  // 0x08

    Target* Get() { return (*(const unsigned char*)&nValue & 1) ? (Target*)(nValue & ~1ull) : (Target*)this; }
};

__forceinline int Call(Function_1412C7720<TransferTarget_1412C7720>& tFunction, void* pData, unsigned long long nSize)
{
    return tFunction.Get()->Invoke(pData, nSize);
}

struct FrameParser_1412C7720
{
    FrameHeader_1412CB640 tHeader;                  // 0x00
    int nState;                                     // 0x18
    unsigned long long nOffset;                     // 0x20

    // How many bytes the parser needs in its next step.
    __forceinline unsigned long long GetNeeded() const
    {
        switch (nState)
        {
        case 0:
            return 2;
        case 1:
        {
            unsigned long long n = tHeader.nPayloadLength < 0x7E ? 0 : tHeader.nPayloadLength == 0x7E ? 2 : 8;
            return n + (tHeader.bMasked ? 4 : 0);
        }
        case 2:
        case 3:
            return tHeader.nPayloadLength - nOffset;
        }
        return 0;
    }
    bool sub_00000001412CB7F0(const char* pData, unsigned long long nSize);   // 0x00000001412CB7F0
};

struct Connection_1412C7720
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool IsServer();

    char aUnknown08[0x10 - 0x08];
    Function_1412C7720<TransferTarget_1412C7720> tReceive;   // 0x10
    Function_1412C7720<TransferTarget_1412C7720> tSend;      // 0x38
    char aUnknown60[0x148 - 0x60];
    FrameParser_1412C7720 tParser;                  // 0x148
    char aUnknown170[0x180 - 0x170];
    unsigned char tMessages[0x20];                  // 0x180
    Buffer_140644B90 tInput;                        // 0x1A0
    unsigned long long nInputCapacity;              // 0x1B0
    unsigned long long nReceived;                   // 0x1B8
    Buffer_140644B90 tOutput;                       // 0x1C0
    char aUnknown1D0[0x228 - 0x1D0];
    Function_1412C7720<ClockTarget_1412C7720> tClock;        // 0x228
    long long nPingInterval;                        // 0x250
    char aUnknown258[0x260 - 0x258];
    bool bPing;                                     // 0x260
    long long nNextPing;                            // 0x268
    long long nDeadline;                            // 0x270

    void sub_00000001412C7BC0(unsigned char nOpcode, const char* pData, unsigned long long nSize);   // 0x00000001412C7BC0
    __forceinline void WriteFrame(unsigned char nOpcode, const Clock_1412C7720& tNow)
    {
        bool bMasked = false;
        FrameHeaderLocal_1412C7720 tLocal;
        FrameHeader_1412CB640& tHeader = tLocal.tHeader;
        long long n = nPingInterval; (&nNextPing)[n - nPingInterval] = tNow.nValue + n;
        tHeader.bFin = true;
        tHeader.bRsv1 = false;
        tHeader.bRsv2 = false;
        tHeader.bRsv3 = false;
        // non-original: the virtual call written out through a pointer the compiler resolves late, so its table is read
        // after the store above
        Connection_1412C7720* pThis = (Connection_1412C7720*)((char*)this + (nPingInterval - nPingInterval));
        void** ppVtbl = *(void***)pThis;
        tHeader.nMaskKey = 0;
        tHeader.nOpcode = nOpcode;
        if (!((bool (*)(Connection_1412C7720*))ppVtbl[5])(this))
            bMasked = true;
        tHeader.nPayloadLength = 0;
        tHeader.bMasked = bMasked;
        unsigned long long nBits = 16;
        unsigned long long nFrameSize = (bMasked ? nBits + 32 : nBits) >> 3;
        unsigned long long nOffset = tOutput.nSize;
        sub_0000000140644B90(&tOutput, nOffset + nFrameSize);
        sub_00000001412CB640(&tHeader, nullptr, 0, (unsigned char*)tOutput.pData + nOffset, nFrameSize);
    }
    int sub_00000001412C7720(bool* pIdle);
};

static __forceinline void Erase_1412C7720(Buffer_140644B90& t, char* pFirst, char* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nCount = t.pData + t.nSize - pLast;
        memcpy(pFirst, pLast, nCount);
        t.nSize = pFirst + nCount - t.pData;
    }
}

// Moves the connection on: receives and parses the next part of a frame, sends a ping when one is due and writes what
// waits in the output. Clears *pIdle when anything moved. Returns 3 for a bad frame, 4 when the other end did not answer
// in time, else 0.
// 0x00000001412C7720
int Connection_1412C7720::sub_00000001412C7720(bool* pIdle)
{
    unsigned long long nNeeded = tParser.GetNeeded();
    if (nNeeded > 0x200000)
        return 3;
    unsigned long long nSize = nNeeded <= 0x400 ? 0x400 : nNeeded;
    if (tInput.nSize != nSize)
        sub_0000000140644B90(&tInput, nSize);
    unsigned long long nLeft = nNeeded - nReceived;
    if (nLeft != 0)
    {
        int n = Call(tReceive, tInput.pData + nReceived, nLeft);
        if (n > 0)
        {
            nReceived += n;
            *pIdle = false;
        }
    }
    if (nReceived >= nNeeded)
    {
        int nState = tParser.nState;
        if (!tParser.sub_00000001412CB7F0(tInput.pData, nReceived))
            return 3;
        if (nState == 2)
            sub_00000001412C7BC0(tParser.tHeader.nOpcode, tInput.pData, nNeeded);
        else if (nState == 0)
        {
            if (tParser.nState == 0)
                sub_00000001412C7BC0(tParser.tHeader.nOpcode, nullptr, 0);
        }
        else if (nState == 3)
        {
            String_1412C7720 tMessage(tInput.pData, nNeeded);
            new (sub_000000014009A6D0((Deque_000000014009A570*)tMessages)) String_1412C7720(tMessage);
        }
        nReceived = 0;
        *pIdle = false;
    }
    if (bPing)
    {
        Clock_1412C7720 tNow = tClock.Get()->Invoke();
        if (Less((Clock_1412C7720&)nNextPing, tNow))
        {
            WriteFrame(9, tNow);
        }
        else if (nDeadline != 0 && Less((Clock_1412C7720&)nDeadline, tNow))
            return 4;
    }
    unsigned long long nWaiting = tOutput.nSize;
    if (nWaiting != 0)
    {
        int n = Call(tSend, tOutput.pData, nWaiting);
        if (n > 0)
        {
            Erase_1412C7720(tOutput, tOutput.pData, tOutput.pData + n);
            *pIdle = false;
        }
    }
    return 0;
}
