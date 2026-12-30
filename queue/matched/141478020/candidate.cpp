// iblis: std:c++17
struct Bytes_141478020;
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
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)
struct Allocator_141478310
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
__forceinline Allocator_141478310* GetAllocator() { return reinterpret_cast<Allocator_141478310*>(FOG_GetAllocator()); }

struct Bytes_141478020;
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
    String_1400357E0(const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
    __forceinline explicit String_1400357E0(const Bytes_141478020& tBytes);
    __forceinline void Prepare(unsigned long long n)
    {
        if (n >= 16)
        {
            pData = static_cast<char*>(GetAllocator()->Allocate(n + 1, 0x10));
            nCapacity = n;
            bNotOwned = 0;
        }
        else
        {
            pData = aBuffer;
            nCapacity = 15;
            bNotOwned = 1;
        }
    }
    __forceinline void Init(const char* pText, unsigned long long n)
    {
        Prepare(n);
        memcpy(pData, pText, n);
        pData[n] = 0;
        nSize = n;
    }
    __forceinline void Init(const unsigned char* pFirst, const unsigned char* pLast)
    {
        const unsigned long long n = pLast - pFirst;
        Init(reinterpret_cast<const char*>(pFirst), n);
    }
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};

struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
__forceinline void Move(String_1400357E0& t, String_1400357E0& tFrom) { reinterpret_cast<String_14007A040&>(t).MoveFrom(reinterpret_cast<String_14007A040&>(tFrom)); }
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" __declspec(dllimport) int __stdcall ReadFile(void* hFile, void* pBuffer, unsigned int nBytesToRead, unsigned int* pBytesRead, void* pOverlapped);
extern "C" __declspec(dllimport) unsigned int __stdcall GetLastError();
String_1400357E0 sub_0000000141477E50(const String_1400357E0& tFolder, void* pFirst);   // 0x0000000141477E50
struct SystemError_140B4C340
{
    unsigned int nCode;
};
// noalias (non-original): the link had this function's body and knew that it keeps no address
__declspec(noalias) SystemError_140B4C340 sub_0000000140B4C340(void** phFile, const char* szPath, unsigned int nMode, unsigned int nFlags);   // 0x0000000140B4C340
extern const int g_000000014157AB8C;   // 0x000000014157AB8C
struct ByteRange_1400E84F0
{
    unsigned char* pBegin;                      // 0x00
    unsigned char* pEnd;                        // 0x08
    unsigned long long nUnknown10;              // 0x10
};
struct ByteVector_1400E84F0;
// noalias (non-original), for the same reason
__declspec(noalias) ByteRange_1400E84F0* InsertGap(ByteVector_1400E84F0* pVector, ByteRange_1400E84F0* pResult, unsigned char* pWhere, unsigned long long nCount);   // 0x00000001400E8FB0
// iblis: differs the member written as a free function, with the result pointer in rdx, as the other callers have it
// The bytes that were read.
struct Bytes_141478020
{
    unsigned char* pData;                       // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Bytes_141478020() : pData(nullptr) { nCapacity = 0; bNotOwned = 0; nSize = 0; }
    __forceinline ~Bytes_141478020()
    {
        if (!bNotOwned)
            GetAllocator()->Free(pData);
    }
    __forceinline void Append(const unsigned char* pFirst, const unsigned char* pLast)
    {
        ByteRange_1400E84F0 tGap;
        InsertGap(reinterpret_cast<ByteVector_1400E84F0*>(this), &tGap, pData + nSize, pLast - pFirst);
        unsigned char* pMid = tGap.pEnd;
        const unsigned long long nAssigned = pMid - tGap.pBegin;
        if (nAssigned)
        {
            memcpy(tGap.pBegin, pFirst, nAssigned);
            pFirst += nAssigned;
        }
        const unsigned char* pSrc = pFirst;
        for (const unsigned char* p = pSrc; p != pLast; ++p)
            pMid[p - pSrc] = *p;
    }
};
__forceinline String_1400357E0::String_1400357E0(const Bytes_141478020& tBytes)
{
    Init(tBytes.pData, tBytes.pData + tBytes.nSize);
}
// An open file, closed at the end of its scope.
struct File_141478020
{
    void* hFile;

    __forceinline File_141478020() : hFile(reinterpret_cast<void*>(-1)) {}
    __forceinline ~File_141478020()
    {
        if (hFile != reinterpret_cast<void*>(-1))
            CloseHandle(hFile);
    }
    __forceinline SystemError_140B4C340 Read(void* pBuffer, unsigned int nSize, unsigned int& nRead)
    {
        unsigned int n;
        if (!ReadFile(hFile, pBuffer, nSize, &n, nullptr))
        {
            nRead = 0;
            const unsigned int nError = GetLastError();
            const SystemError_140B4C340 tError = { nError == 0x6D ? g_000000014157AB8C : nError };
            return tError;
        }
        nRead = n;
        return *reinterpret_cast<const SystemError_140B4C340*>(&g_000000014157AB8C);
    }
};
__forceinline bool ReadFrom(const String_1400357E0& tFolder, void* pName, Bytes_141478020& tBytes)
{
    const String_1400357E0& tPath = sub_0000000141477E50(tFolder, pName);
    if (tPath.nSize != 0)
    {
        File_141478020 tFile;
        if (sub_0000000140B4C340(&tFile.hFile, tPath.pData, 2, 0).nCode == 0)
        {
            unsigned char aBuffer[0x800];
            for (;;)
            {
                unsigned int nRead;
                if (tFile.Read(aBuffer, sizeof(aBuffer), nRead).nCode != 0 || nRead == 0)
                    break;
                tBytes.Append(aBuffer, aBuffer + nRead);
            }
            return true;
        }
    }
    return false;
}
__forceinline void Assign(String_1400357E0& tText, const Bytes_141478020& tBytes)
{
    String_1400357E0 tRead(tBytes);
    (void)*tRead.pData;
    Move(tText, tRead);
}
// Reads a file in a folder into a text. False when there is no such file; the text is empty then.
// 0x0000000141478020
bool sub_0000000141478020(const String_1400357E0& tFolder, void* pFirst, void* pSecond)
{
    String_1400357E0& tText = *static_cast<String_1400357E0*>(pSecond);
    *tText.pData = 0;
    tText.nSize = 0;
    Bytes_141478020 tBytes;
    const bool bRead = ReadFrom(tFolder, pFirst, tBytes);
    Assign(tText, tBytes);
    return bRead;
}
