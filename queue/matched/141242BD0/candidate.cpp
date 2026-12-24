struct FrameHeader_141246AF0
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
struct FrameHeaderLocal_141242BD0
{
    union
    {
        FrameHeader_141246AF0 tHeader;
        const void* apUnused[3];
    };
};

bool sub_0000000141246AF0(const FrameHeader_141246AF0* pHeader, const void* pPayload, unsigned long long nPayloadSize, unsigned char* pOut, unsigned long long nOutSize);   // 0x0000000141246AF0

struct Buffer_1405D5220
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};

extern "C" void* memcpy(void*, const void*, unsigned long long);
void sub_00000001405D5220(Buffer_1405D5220* pThis, unsigned long long nSize);   // 0x00000001405D5220

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Element_0000000140089E70;
struct Deque_0000000140089E70;
Element_0000000140089E70* sub_0000000140089FD0(Deque_0000000140089E70* pThis);   // 0x0000000140089FD0
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_141242BD0
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
    unsigned long long nCapacity : 63;              // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                               // 0x18

    String_141242BD0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    String_141242BD0(const String_141242BD0& t) { sub_000000014005CDB0((String_1400357E0*)this, t.pData, t.nSize); }
    ~String_141242BD0()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct Clock_141242BD0
{
    long long nValue;

    Clock_141242BD0() : nValue(0) {}
    Clock_141242BD0(const Clock_141242BD0& t) : nValue(t.nValue) {}
};
// non-original: by value, which decides the registers of the two times
__forceinline bool Less(Clock_141242BD0 a, Clock_141242BD0 b) { return a.nValue < b.nValue; }
struct TransferTarget_141242BD0
{
    virtual void* Destroy(unsigned int nFlags);
    virtual int Invoke(void* const& pData, const unsigned long long& nSize);
};
struct ClockTarget_141242BD0
{
    virtual void* Destroy(unsigned int nFlags);
    virtual Clock_141242BD0 Invoke();
};
// blz::function: bit 0 set means that the slot holds a heap pointer
template <class Target> struct Function_141242BD0
{
    unsigned long long nValue;                      // 0x00
    unsigned long long aInline[4];                  // 0x08

    Target* Get() { return (*(const unsigned char*)&nValue & 1) ? (Target*)(nValue & ~1ull) : (Target*)this; }
};

__forceinline int Call(Function_141242BD0<TransferTarget_141242BD0>& tFunction, void* pData, unsigned long long nSize)
{
    return tFunction.Get()->Invoke(pData, nSize);
}

struct FrameParser_141242BD0
{
    FrameHeader_141246AF0 tHeader;                  // 0x00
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
    bool sub_0000000141246CA0(const char* pData, unsigned long long nSize);   // 0x0000000141246CA0
};

struct Connection_141242BD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool IsServer();

    char aUnknown08[0x10 - 0x08];
    Function_141242BD0<TransferTarget_141242BD0> tReceive;   // 0x10
    Function_141242BD0<TransferTarget_141242BD0> tSend;      // 0x38
    char aUnknown60[0x148 - 0x60];
    FrameParser_141242BD0 tParser;                  // 0x148
    char aUnknown170[0x180 - 0x170];
    unsigned char tMessages[0x20];                  // 0x180
    Buffer_1405D5220 tInput;                        // 0x1A0
    unsigned long long nInputCapacity;              // 0x1B0
    unsigned long long nReceived;                   // 0x1B8
    Buffer_1405D5220 tOutput;                       // 0x1C0
    char aUnknown1D0[0x228 - 0x1D0];
    Function_141242BD0<ClockTarget_141242BD0> tClock;        // 0x228
    long long nPingInterval;                        // 0x250
    char aUnknown258[0x260 - 0x258];
    bool bPing;                                     // 0x260
    long long nNextPing;                            // 0x268
    long long nDeadline;                            // 0x270

    void sub_0000000141243070(unsigned char nOpcode, const char* pData, unsigned long long nSize);   // 0x0000000141243070
    __forceinline void WriteFrame(unsigned char nOpcode, const Clock_141242BD0& tNow)
    {
        bool bMasked = false;
        FrameHeaderLocal_141242BD0 tLocal;
        FrameHeader_141246AF0& tHeader = tLocal.tHeader;
        long long n = nPingInterval; (&nNextPing)[n - nPingInterval] = tNow.nValue + n;
        tHeader.bFin = true;
        tHeader.bRsv1 = false;
        tHeader.bRsv2 = false;
        tHeader.bRsv3 = false;
        // non-original: the virtual call written out through a pointer the compiler resolves late, so its table is read
        // after the store above
        Connection_141242BD0* pThis = (Connection_141242BD0*)((char*)this + (nPingInterval - nPingInterval));
        void** ppVtbl = *(void***)pThis;
        tHeader.nMaskKey = 0;
        tHeader.nOpcode = nOpcode;
        if (!((bool (*)(Connection_141242BD0*))ppVtbl[5])(this))
            bMasked = true;
        tHeader.nPayloadLength = 0;
        tHeader.bMasked = bMasked;
        unsigned long long nBits = 16;
        unsigned long long nFrameSize = (bMasked ? nBits + 32 : nBits) >> 3;
        unsigned long long nOffset = tOutput.nSize;
        sub_00000001405D5220(&tOutput, nOffset + nFrameSize);
        sub_0000000141246AF0(&tHeader, nullptr, 0, (unsigned char*)tOutput.pData + nOffset, nFrameSize);
    }
    int sub_0000000141242BD0(bool* pIdle);
};

static __forceinline void Erase_141242BD0(Buffer_1405D5220& t, char* pFirst, char* pLast)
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
// 0x0000000141242BD0
int Connection_141242BD0::sub_0000000141242BD0(bool* pIdle)
{
    unsigned long long nNeeded = tParser.GetNeeded();
    if (nNeeded > 0x200000)
        return 3;
    unsigned long long nSize = nNeeded <= 0x400 ? 0x400 : nNeeded;
    if (tInput.nSize != nSize)
        sub_00000001405D5220(&tInput, nSize);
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
        if (!tParser.sub_0000000141246CA0(tInput.pData, nReceived))
            return 3;
        if (nState == 2)
            sub_0000000141243070(tParser.tHeader.nOpcode, tInput.pData, nNeeded);
        else if (nState == 0)
        {
            if (tParser.nState == 0)
                sub_0000000141243070(tParser.tHeader.nOpcode, nullptr, 0);
        }
        else if (nState == 3)
        {
            String_141242BD0 tMessage(tInput.pData, nNeeded);
            new (sub_0000000140089FD0((Deque_0000000140089E70*)tMessages)) String_141242BD0(tMessage);
        }
        nReceived = 0;
        *pIdle = false;
    }
    if (bPing)
    {
        Clock_141242BD0 tNow = tClock.Get()->Invoke();
        if (Less((Clock_141242BD0&)nNextPing, tNow))
        {
            WriteFrame(9, tNow);
        }
        else if (nDeadline != 0 && Less((Clock_141242BD0&)nDeadline, tNow))
            return 4;
    }
    unsigned long long nWaiting = tOutput.nSize;
    if (nWaiting != 0)
    {
        int n = Call(tSend, tOutput.pData, nWaiting);
        if (n > 0)
        {
            Erase_141242BD0(tOutput, tOutput.pData, tOutput.pData + n);
            *pIdle = false;
        }
    }
    return 0;
}
