// iblis: std:c++17
#include <string.h>
#pragma function(memset)
extern "C" int __cdecl wcscat_s(wchar_t* szTarget, unsigned long long nSize, const wchar_t* szSource);   // 0x00000001414FC830
extern "C" __declspec(dllimport) long __stdcall SHGetFolderPathW(void* hWindow, int nFolder, void* hToken, unsigned long nFlags, wchar_t* szPath);

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// Text with its own storage; the top bit of the capacity says that it is not owned.
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
// The library's file stream for reading: a stream with a virtual ios base over a buffer that reads a file.
struct FileBufferTag {};
struct FileBuffer
{
    FileBuffer();   // 0x00000001410BED80
    __forceinline FileBuffer(FileBufferTag) : FileBuffer() {}
    ~FileBuffer();   // 0x00000001410BE8E0
    FileBuffer* Open(const wchar_t* szPath, unsigned int nMode);   // 0x00000001412D2A70

    void* a00[7];                           // 0x00
    void* pFile;                            // 0x38
    void* a40[6];                           // 0x40
};
extern const char g_00000001416459C8[];   // 0x00000001416459C8
struct IosBase
{
    IosBase() : pBuffer(nullptr), nState(0) {}
    ~IosBase() {}
    virtual void* DeletingDestructor(unsigned int nFlags);   // 0x00000001402D97C0

    void Init(FileBuffer* p) { pBuffer = p; nState = p == nullptr; }
    void Clear()
    {
        nState = 0;
        if (!pBuffer)
            nState |= 1;
    }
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
static __forceinline void SetVtable2(struct IosBase* p) { *(const void**)p = g_00000001416459C8; }
struct __declspec(novtable) InStream : virtual IosBase
{
    explicit InStream(FileBuffer* p) : nCount(0) { Init(p); }
    ~InStream() { *(const void**)static_cast<IosBase*>(this) = g_00000001416459C8; }
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001402DD670

    long long nCount;                       // 0x08
};
extern const char g_000000014170C2D0[];   // 0x000000014170C2D0
struct __declspec(novtable) FileStream : InStream
{
    // The stream's own vtable, which __declspec(novtable) leaves out here: the original stores it in the constructor only.
    __forceinline FileStream() : InStream(&tBuffer), tBuffer(SetVtable()) {}
    __forceinline FileBufferTag SetVtable()
    {
        *(const void**)static_cast<IosBase*>(this) = g_000000014170C2D0;
        return FileBufferTag();
    }
    ~FileStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001412BC330
    void Open(const wchar_t* szPath, unsigned int nMode)
    {
        if (tBuffer.Open(szPath, nMode))
            Clear();
        else
            SetState(4);
    }
    bool IsOpen() const { return tBuffer.pFile != nullptr; }
    FileBuffer tBuffer;                     // 0x10
};
struct StreamBufIterator_1412BC3C0
{
    FileBuffer* pBuffer;                    // 0x00

    StreamBufIterator_1412BC3C0() : pBuffer(nullptr) {}
    StreamBufIterator_1412BC3C0(const FileStream& tStream) : pBuffer(tStream.pBuffer) {}
};
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    __forceinline ~String_1400357E0()
    {
        if (!bLocal)
        {
            char* const pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};
String_1400357E0 sub_00000001412BC3C0(StreamBufIterator_1412BC3C0* pFirst, StreamBufIterator_1412BC3C0* pLast);   // 0x00000001412BC3C0
// iblis: differs it returns its string by value, so the result address is the hidden first argument that its own source spells out
__forceinline void Take(String_14007A040& tTo, String_1400357E0&& tFrom) { tTo.MoveFrom(reinterpret_cast<String_14007A040&>(tFrom)); }
// Fills the text with everything between two places in a stream.
__forceinline void Assign(String_14007A040& tTo, StreamBufIterator_1412BC3C0 tFirst, StreamBufIterator_1412BC3C0 tLast) { Take(tTo, sub_00000001412BC3C0(&tFirst, &tLast)); }
struct Settings_1412D1910
{
    void* p00;                              // 0x00
    unsigned long long nSize;               // 0x08
};

// Reads the client SDK's cookie file whole. False when there is no name to ask for, or no such file.
// 0x00000001412D1910
bool sub_00000001412D1910(const Settings_1412D1910* pSettings, void* pUnused, String_14007A040* pText)
{
    if (pSettings->nSize == 0)
        return false;
    wchar_t szPath[0x208] = {};
    if (SHGetFolderPathW(nullptr, 0x1C, nullptr, 0, szPath) != 0)
        return false;
    wcscat_s(szPath, 0x208, L"\\Blizzard Entertainment\\ClientSdk\\cookie.bin");
    FileStream tFile;
    tFile.Open(szPath, 0xC);
    if (!tFile.IsOpen())
        return false;
    Assign(*pText, StreamBufIterator_1412BC3C0(tFile), StreamBufIterator_1412BC3C0());
    return true;
}
