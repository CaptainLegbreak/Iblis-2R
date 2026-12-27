#include <string.h>
// Makes a watcher for changes to a file or a folder. For a file it watches the folder that holds it. Returns false,
// with nothing left behind, when the path doesn't exist or can't be watched.

struct IAllocator_140B53F60;

struct IAllocatorVtbl_140B53F60
{
    void* pSlot0;                                                                               // 0x00
    void* (*Allocate)(IAllocator_140B53F60* pThis, unsigned long long nSize, unsigned long long nAlign);   // 0x08
    void* pSlot2;                                                                               // 0x10
    void* pSlot3;                                                                               // 0x18
    void (*Free)(IAllocator_140B53F60* pThis, void* pMemory);                                   // 0x20
};

struct IAllocator_140B53F60
{
    IAllocatorVtbl_140B53F60* pVtbl;        // 0x00
};

struct TaggedSlot14007E4D0
{
    unsigned long long nValue;
};

struct DirectoryWatch_140B53DF0
{
    char szPath[0x30C];                     // 0x000
    char szFile[0x30C];                     // 0x30C: empty when the folder itself is watched
    bool bSubtree;                          // 0x618
    char _unk0x619[0x7];
    TaggedSlot14007E4D0 tCallback;          // 0x620
    char _unk0x628[0x20];
    IAllocator_140B53F60* pAllocator;       // 0x648
    char _unk0x650[0x8];
    void* hDirectory;                       // 0x658
    char _unk0x660[0x1030];
};

extern IAllocator_140B53F60 g_0000000141C25D68;   // 0x0000000141C25D68

void sub_000000014007E4D0(TaggedSlot14007E4D0* pSlot);   // 0x000000014007E4D0
void sub_0000000140752C90(char* pDest, const char* pPath);   // 0x0000000140752C90
bool sub_0000000140B4BEE0(const char* path);   // 0x0000000140B4BEE0
void sub_0000000140B4C850(char* szOut, unsigned long long nSize, const char* szPath);   // 0x0000000140B4C850
// iblis: differs the size is a size_t
void sub_0000000140B4CA00(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140B4CA00
unsigned long sub_0000000140B4D230(char* szPath);   // 0x0000000140B4D230
bool sub_0000000140B4D3A0(const char* path);   // 0x0000000140B4D3A0
bool sub_0000000140B53DF0(DirectoryWatch_140B53DF0* pWatch);   // 0x0000000140B53DF0

inline DirectoryWatch_140B53DF0* CreateWatch(IAllocator_140B53F60* pAllocator)
{
    DirectoryWatch_140B53DF0* pWatch = (DirectoryWatch_140B53DF0*)pAllocator->pVtbl->Allocate(pAllocator, sizeof(DirectoryWatch_140B53DF0), 8);
    memset(pWatch, 0, sizeof(DirectoryWatch_140B53DF0));
    pWatch->tCallback.nValue = 1;
    pWatch->hDirectory = (void*)-1;
    return pWatch;
}

// Destroys the watcher again unless it is released.
struct WatchGuard_140B53F60
{
    IAllocator_140B53F60* pAllocator;
    DirectoryWatch_140B53DF0*& pWatch;
    bool bActive;

    WatchGuard_140B53F60(IAllocator_140B53F60* pAllocator_, DirectoryWatch_140B53DF0*& pWatch_)
        : pAllocator(pAllocator_), pWatch(pWatch_), bActive(true)
    {
    }

    ~WatchGuard_140B53F60()
    {
        if (bActive && pWatch)
        {
            sub_000000014007E4D0(&pWatch->tCallback);
            pAllocator->pVtbl->Free(pAllocator, pWatch);
        }
    }

    void Release()
    {
        bActive = false;
    }
};

inline bool IsSeparator(char ch)
{
    return ch == '/' || ch == '\\';
}

inline bool IsRootPath(const char* szPath)
{
    return IsSeparator(szPath[0]) || (szPath[0] && szPath[1] == ':' && IsSeparator(szPath[2]));
}

inline void CopyString(char* szDest, unsigned long long nSize, const char* szSource)
{
    const unsigned long long nLength = strlen(szSource);
    const unsigned long long nCopy = nLength < nSize - 1 ? nLength : nSize - 1;
    memcpy(szDest, szSource, nCopy);
    szDest[nCopy] = 0;
}

inline const char* GetFileName(const char* szPath)
{
    const char* pSeparator = nullptr;
    for (const char* p = szPath; *p; ++p)
    {
        if (*p == '/' || *p == '\\')
            pSeparator = p;
    }
    return pSeparator ? pSeparator + 1 : szPath;
}

// 0x0000000140B53F60
bool sub_0000000140B53F60(DirectoryWatch_140B53DF0** ppWatch, void* pUnused, const char* szPath)
{
    DirectoryWatch_140B53DF0* pWatch = CreateWatch(&g_0000000141C25D68);
    WatchGuard_140B53F60 tGuard(&g_0000000141C25D68, pWatch);
    if (IsRootPath(szPath))
    {
        sub_0000000140B4C850(pWatch->szPath, sizeof(pWatch->szPath), szPath);
    }
    else
    {
        char szCurrent[0x30C];
        sub_0000000140B4D230(szCurrent);
        sub_0000000140B4CA00(pWatch->szPath, sizeof(pWatch->szPath), szCurrent, szPath);
    }
    if (sub_0000000140B4BEE0(pWatch->szPath))
    {
        CopyString(pWatch->szFile, sizeof(pWatch->szFile), GetFileName(pWatch->szPath));
        sub_0000000140752C90(pWatch->szPath, pWatch->szPath);
        pWatch->bSubtree = false;
    }
    else if (sub_0000000140B4D3A0(pWatch->szPath))
    {
        pWatch->szFile[0] = 0;
        pWatch->bSubtree = true;
    }
    else
    {
        return false;
    }
    pWatch->pAllocator = &g_0000000141C25D68;
    sub_000000014007E4D0(&pWatch->tCallback);
    if (!sub_0000000140B53DF0(pWatch))
    {
        return false;
    }
    *ppWatch = pWatch;
    tGuard.Release();
    return true;
}
