// iblis: std:c++17
// Reads a data table's file whole into the buffer: data\global\excel under the version's folder.
#include <cstring>
typedef unsigned long long size_t_;

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct D2ArchiveFileStrc;
struct D2ArchiveStrc
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void CloseFile(D2ArchiveFileStrc* pFile);
};
struct D2ArchiveFileStrc
{
    virtual void Slot0();
    virtual void Read(void* pBuffer, size_t_* pSize);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual size_t_ GetSize();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual D2ArchiveStrc* GetArchive();

    char unk0x08[0x130 - 0x08];
    bool bUnk0x130;                         // 0x130
};
D2ArchiveFileStrc* sub_0000000140752630(const char* szFile);   // 0x0000000140752630
// iblis: differs opens the file by its path and is used here through the type it returns; the other unit uses raw pointers

struct StringView
{
    const char* pData;                      // 0x00
    size_t_ nLength;                        // 0x08
};
const char* sub_00000001401F8620(unsigned char nVersion, const StringView* pName);   // 0x00000001401F8620
void sub_0000000140B4CA00(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140B4CA00

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it doesn't own.
struct String_1400357E0
{
    char* pData;                            // 0x00
    size_t_ nSize;                          // 0x08
    size_t_ nCapacity;                      // 0x10
    char aInline[0x10];                     // 0x18

    ~String_1400357E0()
    {
        if ((nCapacity & 0x8000000000000000ull) == 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Buffer
{
    char* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10
};
struct Array_1400E8220;
void sub_0000000140121390(Array_1400E8220* pArray, unsigned long long nSize);   // 0x0000000140121390

// 0x00000001401F84B0
void sub_00000001401F84B0(unsigned char nVersion, const char* szName, Buffer* pBuffer)
{
    char szPath[0x30C];
    {
        const char* pEnd = szName;
        while (*pEnd)
            ++pEnd;
        StringView tName = { szName, (size_t_)(pEnd - szName) };
        memset(szPath, 0, sizeof(szPath));
        sub_0000000140B4CA00(szPath, sizeof(szPath), "data\\global\\excel", sub_00000001401F8620(nVersion, &tName));
    }
    String_1400357E0 tFolder;
    sub_000000014005CDB0(&tFolder, szPath, *szPath ? strlen(szPath) : 0);
    sub_0000000140B4CA00(szPath, sizeof(szPath), tFolder.pData, szName);
    D2ArchiveFileStrc* pFile = sub_0000000140752630(szPath);
    D2ArchiveFileStrc* const& pOpened = pFile;
    D2ArchiveFileStrc* const pArchiveFile = pOpened;
    if (pOpened)
    {
        pArchiveFile->bUnk0x130 = false;
        sub_0000000140121390(reinterpret_cast<Array_1400E8220*>(pBuffer), pArchiveFile->GetSize());
        size_t_ nRead = pBuffer->nCount;
        pArchiveFile->Read(pBuffer->pData, &nRead);
        pArchiveFile->GetArchive()->CloseFile(pArchiveFile);
    }
}
