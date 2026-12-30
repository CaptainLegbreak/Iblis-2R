// iblis: std:c++17
struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);           // +0x20
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60

extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
__forceinline unsigned long long Length(const char* sz) { return *sz ? strlen(sz) : 0; }
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;           // the top bit: the characters are in the local buffer
    char aBuffer[16];                           // 0x18

    __forceinline String_1400357E0() : nSize(0)
    {
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        *pData = 0;
    }
     __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    __forceinline String_1400357E0(const char* sz) { sub_000000014005CDB0(this, sz, Length(sz)); }
    __forceinline String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    __forceinline String_1400357E0(String_1400357E0&& other)
    {
        if (!other.bNotOwned)
        {
            pData = other.pData;
            bNotOwned = 0;
            nSize = other.nSize;
            nCapacity = other.nCapacity;
            other.pData = other.aBuffer;
            other.nSize = 0;
            other.nCapacity = 15;
            other.bNotOwned = 1;
            other.pData[0] = 0;
        }
        else
            sub_000000014005CDB0(this, other.pData, other.nSize);
    }
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
__forceinline void Move(String_1400357E0& t, const String_1400357E0& tFrom) { reinterpret_cast<String_14007A040&>(t).MoveFrom(reinterpret_cast<String_14007A040&>(const_cast<String_1400357E0&>(tFrom))); }
struct Allocator_141478310
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
__forceinline Allocator_141478310* GetAllocator() { return reinterpret_cast<Allocator_141478310*>(FOG_GetAllocator()); }
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" __declspec(dllimport) int __stdcall WriteFile(void* hFile, const void* pBuffer, unsigned int nBytesToWrite, unsigned int* pBytesWritten, void* pOverlapped);
extern "C" __declspec(dllimport) unsigned int __stdcall GetLastError();
String_1400357E0 sub_0000000141477E50(const String_1400357E0& tFolder, void* pFirst);   // 0x0000000141477E50
void sub_0000000141477CA0(const String_1400357E0& tPath, String_1400357E0& tFolder, String_1400357E0& tName);   // 0x0000000141477CA0
void sub_0000000141476D80(const String_1400357E0& tFolder);   // 0x0000000141476D80
struct SystemError_140B4C340
{
    unsigned int nCode;
};
// noalias (non-original): the link had this function's body and knew that it keeps no address
__declspec(noalias) SystemError_140B4C340 sub_0000000140B4C340(void** phFile, const char* szPath, unsigned int nMode, unsigned int nFlags);   // 0x0000000140B4C340
extern const int g_000000014157AB8C;   // 0x000000014157AB8C
// An open file, closed at the end of its scope.
struct File_141478310
{
    void* hFile;

    __forceinline File_141478310() : hFile(reinterpret_cast<void*>(-1)) {}
    __forceinline ~File_141478310()
    {
        if (hFile != reinterpret_cast<void*>(-1))
            CloseHandle(hFile);
    }
    __forceinline void Close()
    {
        if (hFile != reinterpret_cast<void*>(-1))
        {
            CloseHandle(hFile);
            hFile = reinterpret_cast<void*>(-1);
        }
    }
    __forceinline SystemError_140B4C340 Write(const void* pData, unsigned int nSize)
    {
        unsigned int nWritten;
        if (!WriteFile(hFile, pData, nSize, &nWritten, nullptr))
        {
            const SystemError_140B4C340 tError = { GetLastError() };
            return tError;
        }
        return *reinterpret_cast<const SystemError_140B4C340*>(&g_000000014157AB8C);
    }
};
// The bytes to write.
struct Bytes_141478310
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08

    __forceinline Bytes_141478310(const char* pFirst, unsigned long long n)
    {
        const char* const pLast = pFirst + n;
        nSize = n;
        pData = static_cast<char*>(GetAllocator()->Allocate(nSize, 0x10));
        const char* const pStart = pFirst;
        for (; pFirst != pLast; ++pFirst)
            pData[pFirst - pStart] = *pFirst;
    }
    __forceinline ~Bytes_141478310() { GetAllocator()->Free(pData); }
};
struct Text
{
    const char* pData;                          // 0x00
    unsigned long long nSize;                   // 0x08
};
__forceinline bool WriteTo(const String_1400357E0& tFolder, const String_1400357E0& tName, const Bytes_141478310& tBytes)
{
    if (tName.nSize == 0)
        return false;
    String_1400357E0 tDirectory;
    String_1400357E0 tFileName;
    const String_1400357E0& tPath = sub_0000000141477E50(tFolder, const_cast<String_1400357E0*>(&tName));
    sub_0000000141477CA0(tPath, tDirectory, tFileName);
    sub_0000000141476D80(tDirectory);
    File_141478310 tFile;
    if (sub_0000000140B4C340(&tFile.hFile, tPath.pData, 4, 0).nCode == 0)
    {
        const SystemError_140B4C340 tError = tFile.Write(tBytes.pData, static_cast<unsigned int>(tBytes.nSize));
        tFile.Close();
        return tError.nCode == 0;
    }
    return false;
}
// Writes a text to a file in a folder, and makes the folder when it isn't there.
// 0x0000000141478310
bool sub_0000000141478310(const String_1400357E0& tFolder, const String_1400357E0& tName, const Text& tText)
{
    const Bytes_141478310 tBytes(tText.pData, tText.nSize);
    return WriteTo(tFolder, tName, tBytes);
}
