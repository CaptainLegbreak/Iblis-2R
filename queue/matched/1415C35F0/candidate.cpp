// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// blz::string: 24 bytes of header, then a 16-byte inline buffer.
class String
{
public:
    String() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { pData[0] = 0; }
    String(const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
    ~String()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }

    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
// The library's string stream: a stream with a virtual ios base over a buffer that writes into a string.
struct StreamBuffer
{
    StreamBuffer() : pGetStart(nullptr), pGet(nullptr), pGetEnd(nullptr), pPutStart(nullptr), pPut(nullptr), pPutEnd(nullptr) {}
    ~StreamBuffer() {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;

    char* pGetStart;    // 0x08
    char* pGet;         // 0x10
    char* pGetEnd;      // 0x18
    char* pPutStart;    // 0x20
    char* pPut;         // 0x28
    char* pPutEnd;      // 0x30
};
struct StringBuffer : StreamBuffer   // vtable 0x0000000141732118
{
    explicit StringBuffer(int nOpenMode) : nMode(nOpenMode) {}
    ~StringBuffer();   // 0x00000001403265B0
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140326920

    String GetText()
    {
        const unsigned long long nLength = pPut - pPutStart;
        if (nLength > tText.nSize)
        {
            tText.pData[nLength] = 0;
            tText.nSize = nLength;
        }
        return String(tText.pData, tText.nSize);
    }

    String tText;   // 0x38
    int nMode;      // 0x60
};
struct IosBase
{
    IosBase() : pBuffer(nullptr), nState(0) {}
    ~IosBase() {}
    virtual void* DeletingDestructor(unsigned int nFlags);   // 0x0000000140322CB0

    void Init(StreamBuffer* p) { pBuffer = p; nState = p == nullptr; }

    StreamBuffer* pBuffer;   // 0x08
    int nState;              // 0x10
};
#pragma vtordisp(off)   // the image has no displacement field before the virtual base
struct OutStream : virtual IosBase   // vtable 0x0000000141732110
{
    explicit OutStream(StreamBuffer* p) { Init(p); }
    ~OutStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140326AF0
};
struct StringStream : OutStream   // vtable 0x0000000141792910
{
    StringStream() : OutStream(&tBuffer), tBuffer(0x10) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140C804E0

    StringBuffer tBuffer;   // 0x08
};



extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
// std::shared_ptr control block.
struct RefCount_1415C35F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};
struct SharedRef_1415C35F0
{
    void* pObject;                          // 0x00
    RefCount_1415C35F0* pRefCount;          // 0x08
    ~SharedRef_1415C35F0()
    {
        RefCount_1415C35F0* p = pRefCount;
        if (p && _InterlockedExchangeAdd(&p->nUses, -1) == 1)
        {
            p->Destroy();
            long nLeft = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nLeft - 1 == 0)
                p->DeleteThis();
        }
    }
};
// A string as its owner here frees it: it tests the capacity's sign.
struct Text_1415C35F0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, top bit set: inline storage
    char aBuffer[16];                       // 0x18
    ~Text_1415C35F0()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct Report_1415C35F0
{
    SharedRef_1415C35F0 tOwner;             // 0x00
    char unk0x10[8];                        // 0x10
    Text_1415C35F0 sFirst;                  // 0x18
    Text_1415C35F0 sSecond;                 // 0x40
    StringStream tStream;                   // 0x68
};
extern Report_1415C35F0 g_0000000142614FF0;   // 0x0000000142614FF0

// Destroys a global with two strings, a string stream and a shared reference at exit.
// 0x00000001415C35F0
void sub_00000001415C35F0()
{
    g_0000000142614FF0.~Report_1415C35F0();
}
