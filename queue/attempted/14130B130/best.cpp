// iblis: std:c++17
#include <atomic>
#include <new>
// A string with its own storage.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    static void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_141311330
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_141311330() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_141311330(const char* pText, unsigned long long nLength) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline Text_141311330(const Text_141311330& other) { String_1400357E0::sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize); }
    ~Text_141311330()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
};

struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
void sub_0000000140AAA070(Text_141311330* pText, char cOld, char cNew);   // 0x0000000140AAA070
// A path in Windows' own spelling.
struct Path : Text_141311330
{
    __forceinline Path(const Text_141311330& t) : Text_141311330(t) { sub_0000000140AAA070(this, '/', '\\'); }
    __forceinline Path(const char* pText, unsigned long long nLength) : Text_141311330(pText, nLength) {}
    __forceinline void Append(char c)
    {
        const unsigned long long nNew = nSize + 1;
        ((String_1400357E0*)this)->reserve(nNew);
        pData[nSize] = c;
        pData[nNew] = 0;
        nSize = nNew;
    }
    __forceinline Path& operator=(Path&& other) { ((String_14007A040*)this)->MoveFrom((String_14007A040&)other); return *this; }
    __forceinline Path Substr(unsigned long long nFirst) const { return Path(pData + nFirst, nSize - nFirst); }
};

// A folder and a name in it as one path, with one backslash between them.
// 0x000000014130B130
Text_141311330 sub_000000014130B130(const Text_141311330& tFolder, const Text_141311330& tName)
{
    Path tFile(tName);
    Path tPath(tFolder);
    if (tPath.nSize != 0 && tPath.pData[tPath.nSize - 1] != '\\')
        tPath.Append('\\');
    if (tFile.nSize != 0 && tFile.pData[0] == '\\')
        tFile = tFile.Substr(1);
    return (const Text_141311330&)((String_1400357E0*)&(const Path&)Path(tPath.pData, tPath.nSize))->append(tFile.pData, tFile.nSize);
}
