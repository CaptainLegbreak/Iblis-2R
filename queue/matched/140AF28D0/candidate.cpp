// Starts writing a cache entry to its file: the name is the key in big-endian hex plus ".lru" in the system's cache
// folder. When the file can't be opened for writing (mode 4) the entry is marked idle, any handle closed, and the
// error mapped by 0x140AF0070 returned; otherwise the entry is marked busy, the write of its bytes is queued with
// 0x140AF21F0 as the completion, and 0 returned.
#include <stdlib.h>
#include <string.h>
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern const char g_00000001415C32E8[];   // 0x00000001415C32E8

// Writes bytes as lower-case hex text; an empty text when they don't fit.
inline void HexText_140AF0EA0(char* szOut, long long nCapacity, const unsigned char* pSource, long long nSize)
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
            *pOut++ = g_00000001415C32E8[nByte >> 4];
            *pOut++ = g_00000001415C32E8[nByte & 15];
        }
        if (pOut != szOut + nSize * 2)
            *szOut = 0;
        else
            *pOut = 0;
    }
}

void sub_0000000140B4CA00(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140B4CA00
struct Worker_140AC48F0;
unsigned char sub_0000000140AFB040(Worker_140AC48F0* pWorkerArg, void** phFile, const char* szPath, unsigned char nMode);   // 0x0000000140AFB040
int sub_0000000140AF0070(unsigned char nType);   // 0x0000000140AF0070
void sub_0000000140AF21F0(void* pContext, void* pResult, void* pUser);   // 0x0000000140AF21F0
void* sub_0000000140AFB470(Worker_140AC48F0* pContext, void** phFile, const void* pData, unsigned long long nOffset, unsigned int nSize, void (*pfnCallback)(), void* pUser);   // 0x0000000140AFB470

struct Queue_140AF28D0
{
    char unk0x00[0x20];
    void* pContext;                         // 0x20
};

struct System_140AF28D0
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
    Queue_140AF28D0* pQueue;                // 0xA28

    const char* GetFolder() const { return (nFolderFlags & 1) ? aFolder : pFolder; }
};

struct File_140AF28D0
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

struct Entry_140AF28D0
{
    System_140AF28D0* pSystem;              // 0x00
    unsigned long long nKey;                // 0x08
    char unk0x10[0x08];
    File_140AF28D0 tFile;                   // 0x18
    char unk0x20[0x08];
    char* pBuffer;                          // 0x28
    char* pData;                            // 0x30: end of the bytes
    char unk0x38[0x90 - 0x38];
    bool bBusy;                             // 0x90

    int sub_0000000140AF28D0();
};

// 0x0000000140AF28D0
int Entry_140AF28D0::sub_0000000140AF28D0()
{
    const int nSize = (int)(pData - pBuffer);
    const unsigned long long nSwapped = _byteswap_uint64(nKey);
    char szName[0x15];
    HexText_140AF0EA0(szName, 20, (const unsigned char*)&nSwapped, 8);
    memcpy(szName + 16, ".lru", 5);
    char szPath[0x30C];
    sub_0000000140B4CA00(szPath, sizeof(szPath), pSystem->GetFolder(), szName);
    const unsigned char nError = sub_0000000140AFB040((Worker_140AC48F0*)pSystem->pQueue->pContext, &tFile.hFile, szPath, 4);
    if (nError)
    {
        bBusy = false;
        tFile.Close();
        return sub_0000000140AF0070(nError);
    }
    bBusy = true;
    sub_0000000140AFB470((Worker_140AC48F0*)pSystem->pQueue->pContext, &tFile.hFile, pBuffer, 0, nSize, (void (*)())sub_0000000140AF21F0, this);
    return 0;
}
