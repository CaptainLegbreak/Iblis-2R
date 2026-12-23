// iblis: std:c++17
#include <atomic>
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)

// A string with its own storage.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    static void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct Sink_14136AD60
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_14136AD60
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_14136AD60* pSink;                 // 0x28
};
extern char g_0000000141EBD570[];   // 0x0000000141EBD570
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620
bool sub_0000000141329AE0();   // 0x0000000141329AE0
bool sub_0000000141329A30(int nLevel);   // 0x0000000141329A30

struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60

struct Writer_14136AD60
{
    void* aData[0x11];

    Writer_14136AD60();   // 0x0000000140C80420
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_14136AD60
{
    Category_14136AD60** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_140035890 tCategory;             // 0x10
    String_140035890 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_14136AD60 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_14136AD60(Category_14136AD60*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_14136AD60();   // 0x000000014132B4D0
    __forceinline sub_0000000140326C60_Stream* Stream() { return (sub_0000000140326C60_Stream*)&tWriter; }
};
__forceinline int MinLevel_14136AD60()
{
    Category_14136AD60* pCategory = (*(Category_14136AD60**)g_0000000141EBD570);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && g_0000000141EBD620)
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
__forceinline bool IsLogged_14136AD60(int nLevel)
{
    return sub_0000000141329AE0() && MinLevel_14136AD60() <= nLevel && sub_0000000141329A30(nLevel);
}

inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const StringView& tText)
{
    return *sub_0000000140326C60(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const char (&szText)[N])
{
    return *sub_0000000140326C60(&tStream, szText, N - 1);
}
#define LOG_ERROR_14136AD60 if (IsLogged_14136AD60(4)) *LogMessage_14136AD60((*(Category_14136AD60**)g_0000000141EBD570), 4, "", 0).Stream()

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_14136AD60
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_14136AD60() { pData = aBuffer; nSize = 0; nCapacity = 15; bNotOwned = 1; aBuffer[0] = 0; }
    __forceinline Text_14136AD60(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_14136AD60(const Text_14136AD60& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    __forceinline ~Text_14136AD60()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};


// The library's file stream for reading: a stream with a virtual ios base over a buffer that reads a file.
struct FileBufferTag {};
struct FileBuffer
{
    FileBuffer();   // 0x00000001411433C0
    __forceinline FileBuffer(FileBufferTag) : FileBuffer() {}
    ~FileBuffer();   // 0x0000000141142F20
    FileBuffer* Open(const char* szPath, unsigned int nMode);   // 0x00000001411432A0

    void* a00[7];                           // 0x00
    void* pFile;                            // 0x38
    void* a40[6];                           // 0x40
};
struct IosBase
{
    IosBase() : pBuffer(nullptr), nState(0) {}
    ~IosBase() {}
    virtual void* DeletingDestructor(unsigned int nFlags);   // 0x0000000140322CB0

    void Init(FileBuffer* p) { pBuffer = p; nState = p == nullptr; }
    void SetState(int nBits)
    {
        nState |= nBits;
        if (!pBuffer)
            nState |= 1;
    }

    FileBuffer* pBuffer;                    // 0x08
    int nState;                             // 0x10
};
#pragma vtordisp(off)   // the image has no displacement field before the virtual base
struct InStream : virtual IosBase
{
    explicit InStream(FileBuffer* p) : nCount(0) { Init(p); }
    ~InStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140326B60

    long long nCount;                       // 0x08
};
extern const char g_00000001417F97F8[];   // 0x00000001417F97F8
struct __declspec(novtable) FileStream : InStream
{
    // The stream's own vtable, which __declspec(novtable) leaves out here: the original stores it in the constructor only.
    __forceinline FileStream(const Text_14136AD60& tPath, unsigned int nMode) : InStream(&tBuffer), tBuffer(SetVtable())
    {
        if (!tBuffer.Open(tPath.pData, nMode))
            SetState(4);
    }
    __forceinline FileBufferTag SetVtable()
    {
        *(const void**)static_cast<IosBase*>(this) = g_00000001417F97F8;
        return FileBufferTag();
    }
    ~FileStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000141342DD0

    bool IsOpen() const { return tBuffer.pFile != nullptr; }

    FileBuffer tBuffer;                     // 0x10
};
struct IStream_141328210;
IStream_141328210& sub_0000000141328410(IStream_141328210& tStream, unsigned short& nValue);   // 0x0000000141328410
inline sub_0000000140326C60_Stream& operator<<(sub_0000000140326C60_Stream& tStream, const Text_14136AD60& tText)
{
    return *sub_0000000140326C60(&tStream, tText.pData, tText.nSize);
}
const Text_14136AD60& sub_000000014136AF60();   // 0x000000014136AF60
Text_14136AD60 sub_0000000141399F90(const Text_14136AD60& tDirectory, const Text_14136AD60& tName);   // 0x0000000141399F90

// The agent's file, open for reading.
struct AgentFile
{
    FileStream tStream;

    __forceinline AgentFile(const Text_14136AD60& tPath) : tStream(tPath, 8) {}
};
// The port that the running agent listens on, from the file it keeps beside itself; 1120 when that can't be read.
// 0x000000014136B350
unsigned short sub_000000014136B350()
{
    const Text_14136AD60& tDirectory = sub_000000014136AF60();
    if (tDirectory.nSize == 0)
        return 1120;
    Text_14136AD60 tPath = sub_0000000141399F90(tDirectory, Text_14136AD60("Agent.dat", 9));
    AgentFile tAgentFile(tPath);
    FileStream& tFile = tAgentFile.tStream;
    if (!tFile.IsOpen())
    {
        LOG_ERROR_14136AD60 << "Failed to open Agent.dat at path: " << tPath;
        return 1120;
    }
    unsigned short nPort = 0;
    sub_0000000141328410((IStream_141328210&)tFile, nPort);
    if (nPort == 0)
    {
        LOG_ERROR_14136AD60 << "Failed to get port from Agent.dat at path: " << tPath;
        return 1120;
    }
    return nPort;
}
