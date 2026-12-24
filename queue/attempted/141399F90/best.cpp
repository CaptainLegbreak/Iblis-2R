// iblis: std:c++17
#include <atomic>
#include <new>
// A string with its own storage.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    String_140035890& append(const char* pText, unsigned long long nLength);   // 0x000000014005F130
    void reserve(unsigned long long nRequired);   // 0x000000014005CEC0
    static void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Text with its own storage; the top bit of the capacity says that it is not owned.
struct Text_1413A0190
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    __forceinline Text_1413A0190() : pData(aBuffer), nCapacity(15), bNotOwned(1) { nSize = 0; pData[0] = 0; }
    __forceinline Text_1413A0190(const char* pText, unsigned long long nLength) { String_140035890::sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline Text_1413A0190(const Text_1413A0190& other) { String_140035890::sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize); }
    ~Text_1413A0190()
    {
        if (!bNotOwned)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};

struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
void sub_0000000140B23F40(Text_1413A0190* pText, char cOld, char cNew);   // 0x0000000140B23F40
// A path in Windows' own spelling.
struct Path : Text_1413A0190
{
    __forceinline Path(const Text_1413A0190& t) : Text_1413A0190(t) { sub_0000000140B23F40(this, '/', '\\'); }
    __forceinline Path(const char* pText, unsigned long long nLength) : Text_1413A0190(pText, nLength) {}
    __forceinline void Append(char c)
    {
        const unsigned long long nNew = nSize + 1;
        ((String_140035890*)this)->reserve(nNew);
        pData[nSize] = c;
        pData[nNew] = 0;
        nSize = nNew;
    }
    __forceinline Path& operator=(Path&& other) { ((String_140088E90*)this)->MoveFrom((String_140088E90&)other); return *this; }
    __forceinline Path Substr(unsigned long long nFirst) const { return Path(pData + nFirst, nSize - nFirst); }
};

// A folder and a name in it as one path, with one backslash between them.
// 0x0000000141399F90
Text_1413A0190 sub_0000000141399F90(const Text_1413A0190& tFolder, const Text_1413A0190& tName)
{
    Path tFile(tName);
    Path tPath(tFolder);
    if (tPath.nSize != 0 && tPath.pData[tPath.nSize - 1] != '\\')
        tPath.Append('\\');
    if (tFile.nSize != 0 && tFile.pData[0] == '\\')
        tFile = tFile.Substr(1);
    return (const Text_1413A0190&)((String_140035890*)&(const Path&)Path(tPath.pData, tPath.nSize))->append(tFile.pData, tFile.nSize);
}
