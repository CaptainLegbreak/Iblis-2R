// iblis: std:c++17
#include <atomic>
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)

// A string with its own storage.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    static void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct Sink_1412DC3A0
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179 (the original reads it on its own: an atomic)

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Category_1412DC3A0
{
    const char* pName;                      // 0x00
    unsigned long long nNameLength;         // 0x08
    char pad10[0x18];
    Sink_1412DC3A0* pSink;                 // 0x28
};
extern char g_0000000141DCE1A0[];   // 0x0000000141DCE1A0
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268
bool sub_00000001412A3530();   // 0x00000001412A3530
bool sub_00000001412A3480(int nLevel);   // 0x00000001412A3480

struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770

struct Writer_1412DC3A0
{
    void* aData[0x11];

    Writer_1412DC3A0();   // 0x0000000140C04AF0
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_1412DC3A0
{
    Category_1412DC3A0** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_1400357E0 tCategory;             // 0x10
    String_1400357E0 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_1412DC3A0 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_1412DC3A0(Category_1412DC3A0*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->pName, pCategory->nNameLength), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_1412DC3A0();   // 0x00000001412A4F20
    __forceinline sub_00000001402DD770_Stream* Stream() { return (sub_00000001402DD770_Stream*)&tWriter; }
};
__forceinline int MinLevel_1412DC3A0()
{
    Category_1412DC3A0* pCategory = (*(Category_1412DC3A0**)g_0000000141DCE1A0);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && g_0000000141DCE268)
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
__forceinline bool IsLogged_1412DC3A0(int nLevel)
{
    return sub_00000001412A3530() && MinLevel_1412DC3A0() <= nLevel && sub_00000001412A3480(nLevel);
}

inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const StringView& tText)
{
    return *sub_00000001402DD770(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const char (&szText)[N])
{
    return *sub_00000001402DD770(&tStream, szText, N - 1);
}
#define LOG_ERROR_1412DC3A0 if (IsLogged_1412DC3A0(4)) *LogMessage_1412DC3A0((*(Category_1412DC3A0**)g_0000000141DCE1A0), 4, "", 0).Stream()

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_1412DC3A0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1412DC3A0() { pData = aBuffer; nSize = 0; nCapacity = 15; bNotOwned = 1; aBuffer[0] = 0; }
    __forceinline Text_1412DC3A0(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_1412DC3A0(const Text_1412DC3A0& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    __forceinline ~Text_1412DC3A0()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};


// The library's file stream for reading: a stream with a virtual ios base over a buffer that reads a file.
struct FileBufferTag {};
struct FileBuffer
{
    FileBuffer();   // 0x00000001410BED80
    __forceinline FileBuffer(FileBufferTag) : FileBuffer() {}
    ~FileBuffer();   // 0x00000001410BE8E0
    FileBuffer* Open(const char* szPath, unsigned int nMode);   // 0x00000001410BEC60

    void* a00[7];                           // 0x00
    void* pFile;                            // 0x38
    void* a40[6];                           // 0x40
};
struct IosBase
{
    IosBase() : pBuffer(nullptr), nState(0) {}
    ~IosBase() {}
    virtual void* DeletingDestructor(unsigned int nFlags);   // 0x00000001402D97C0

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
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001402DD670

    long long nCount;                       // 0x08
};
extern const char g_000000014170C2D0[];   // 0x000000014170C2D0
struct __declspec(novtable) FileStream : InStream
{
    // The stream's own vtable, which __declspec(novtable) leaves out here: the original stores it in the constructor only.
    __forceinline FileStream(const Text_1412DC3A0& tPath, unsigned int nMode) : InStream(&tBuffer), tBuffer(SetVtable())
    {
        if (!tBuffer.Open(tPath.pData, nMode))
            SetState(4);
    }
    __forceinline FileBufferTag SetVtable()
    {
        *(const void**)static_cast<IosBase*>(this) = g_000000014170C2D0;
        return FileBufferTag();
    }
    ~FileStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001412BC330

    bool IsOpen() const { return tBuffer.pFile != nullptr; }

    FileBuffer tBuffer;                     // 0x10
};
struct IStream_1412A1C60;
IStream_1412A1C60& sub_00000001412A1E60(IStream_1412A1C60& tStream, unsigned short& nValue);   // 0x00000001412A1E60
inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const Text_1412DC3A0& tText)
{
    return *sub_00000001402DD770(&tStream, tText.pData, tText.nSize);
}
const Text_1412DC3A0& sub_00000001412DC5A0();   // 0x00000001412DC5A0
Text_1412DC3A0 sub_000000014130B130(const Text_1412DC3A0& tDirectory, const Text_1412DC3A0& tName);   // 0x000000014130B130

// The agent's file, open for reading.
struct AgentFile
{
    FileStream tStream;

    __forceinline AgentFile(const Text_1412DC3A0& tPath) : tStream(tPath, 8) {}
};
// The port that the running agent listens on, from the file it keeps beside itself; 1120 when that can't be read.
// 0x00000001412DC990
unsigned short sub_00000001412DC990()
{
    const Text_1412DC3A0& tDirectory = sub_00000001412DC5A0();
    if (tDirectory.nSize == 0)
        return 1120;
    Text_1412DC3A0 tPath = sub_000000014130B130(tDirectory, Text_1412DC3A0("Agent.dat", 9));
    AgentFile tAgentFile(tPath);
    FileStream& tFile = tAgentFile.tStream;
    if (!tFile.IsOpen())
    {
        LOG_ERROR_1412DC3A0 << "Failed to open Agent.dat at path: " << tPath;
        return 1120;
    }
    unsigned short nPort = 0;
    sub_00000001412A1E60((IStream_1412A1C60&)tFile, nPort);
    if (nPort == 0)
    {
        LOG_ERROR_1412DC3A0 << "Failed to get port from Agent.dat at path: " << tPath;
        return 1120;
    }
    return nPort;
}
