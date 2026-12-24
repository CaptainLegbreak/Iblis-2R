// Starts writing a cache entry to its file: the name is the key in big-endian hex plus ".lru" in the system's cache
// folder. When the file can't be opened for writing (mode 4) the entry is marked idle, any handle closed, and the
// error mapped by 0x140B69FE0 returned; otherwise the entry is marked busy, the write of its bytes is queued with
// 0x140B6C160 as the completion, and 0 returned.
#include <stdlib.h>
#include <string.h>
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern const char g_00000001416A9258[];   // 0x00000001416A9258

// Writes bytes as lower-case hex text; an empty text when they don't fit.
inline void HexText_140B6AE10(char* szOut, long long nCapacity, const unsigned char* pSource, long long nSize)
{
    if (szOut)
    {
        char* pOut = szOut;
        char* const pEnd = szOut + nCapacity;
        unsigned long long i = 0;
        while (pOut < pEnd)
        {
            if (i >= nSize || (long long)(pEnd - pOut) < 2)
                break;
            const unsigned long long nByte = pSource[i];
            ++i;
            *pOut++ = g_00000001416A9258[nByte >> 4];
            *pOut++ = g_00000001416A9258[nByte & 15];
        }
        if (pOut != szOut + nSize * 2)
            *szOut = 0;
        else
            *pOut = 0;
    }
}

void sub_0000000140BC6E70(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140BC6E70
struct Worker_140B3E8B0;
unsigned char sub_0000000140B74FB0(Worker_140B3E8B0* pWorkerArg, void** phFile, const char* szPath, unsigned char nMode);   // 0x0000000140B74FB0
int sub_0000000140B69FE0(unsigned char nType);   // 0x0000000140B69FE0
void sub_0000000140B6C160(void* pContext, void* pResult, void* pUser);   // 0x0000000140B6C160
void* sub_0000000140B753E0(Worker_140B3E8B0* pContext, void** phFile, const void* pData, unsigned long long nOffset, unsigned int nSize, void (*pfnCallback)(), void* pUser);   // 0x0000000140B753E0

struct Queue_140B6C840
{
    char unk0x00[0x20];
    void* pContext;                         // 0x20
};

struct System_140B6C840
{
    void* pAllocator;                       // 0x00
    unsigned char nFolderFlags;             // 0x08: bit 0, the folder's text is inline
    char unk0x09[0x07];
    union
    {
        char aFolder[0x10];                 // 0x10
        char* pFolder;                      // 0x10
    };
    char unk0x20[0xA28 - 0x20];
    Queue_140B6C840* pQueue;                // 0xA28

    const char* GetFolder() const { return (nFolderFlags & 1) ? aFolder : pFolder; }
};

struct File_140B6C840
{
    void* hFile;

    void Close()
    {
        if (hFile != (void*)-1)
        {
            CloseHandle(hFile);
            hFile = (void*)-1;
        }
    }
};

struct Entry_140B6C840
{
    System_140B6C840* pSystem;              // 0x00
    unsigned long long nKey;                // 0x08
    char unk0x10[0x08];
    File_140B6C840 tFile;                   // 0x18
    char unk0x20[0x08];
    char* pBuffer;                          // 0x28
    char* pData;                            // 0x30: end of the bytes
    char unk0x38[0x90 - 0x38];
    bool bBusy;                             // 0x90

    int sub_0000000140B6C840();
};

// 0x0000000140B6C840
int Entry_140B6C840::sub_0000000140B6C840()
{
    const int nSize = (int)(pData - pBuffer);
    const unsigned long long nSwapped = _byteswap_uint64(nKey);
    char szName[0x15];
    HexText_140B6AE10(szName, 20, (const unsigned char*)&nSwapped, 8);
    memcpy(szName + 16, ".lru", 5);
    char szPath[0x30C];
    sub_0000000140BC6E70(szPath, sizeof(szPath), pSystem->GetFolder(), szName);
    const unsigned char nError = sub_0000000140B74FB0((Worker_140B3E8B0*)pSystem->pQueue->pContext, &tFile.hFile, szPath, 4);
    if (nError)
    {
        bBusy = false;
        tFile.Close();
        return sub_0000000140B69FE0(nError);
    }
    bBusy = true;
    sub_0000000140B753E0((Worker_140B3E8B0*)pSystem->pQueue->pContext, &tFile.hFile, pBuffer, 0, nSize, (void (*)())sub_0000000140B6C160, this);
    return 0;
}
