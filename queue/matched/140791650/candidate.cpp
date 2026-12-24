// Deletes the file a path names: resolves the path through the file system unless it is already a full one, turns it
// into UTF-16 and calls DeleteFileW.
#include <atomic>
#include <intrin.h>
#include <intrin.h>

extern "C" __declspec(dllimport) int __stdcall DeleteFileW(const wchar_t* pszPath);

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;      // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags); // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140791650(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

// Reference-counted text: a negative length word means the characters are on the heap.
struct SharedText_140791650
{
    virtual void Destroy(int nFlags);
    long volatile nRefs; // 0x08
    char unk0x0C[4];
    int nLength; // 0x10
    char unk0x14[0xC];
    union
    {
        char aText[8]; // 0x20
        const char* pText;
    };

    const char* GetText() const
    {
        return nLength < 0 ? pText : aText;
    }
};

struct Path_140791650
{
    SharedText_140791650* pShared; // 0x00

    Path_140791650()
        : pShared(nullptr)
    {
    }
    Path_140791650(const Path_140791650& other)
        : pShared(other.pShared)
    {
        if (pShared)
            ((*(std::atomic<int>*)(&pShared->nRefs))++ + 1);
    }
    __forceinline ~Path_140791650()
    {
        SharedText_140791650* pLast = pShared;
        if (pLast && ((*(std::atomic<int>*)(&pLast->nRefs))-- - 1) == 0)
        {
            pLast->Destroy(0);
            Free_140791650(pLast);
        }
    }

    const char* GetText() const
    {
        return pShared ? pShared->GetText() : nullptr;
    }
};

struct WidePath_140776F60
{
    wchar_t* pData;          // 0x000
    wchar_t aStorage[0x200]; // 0x008

    WidePath_140776F60(const char* pszText); // 0x0000000140776F60
    __forceinline ~WidePath_140776F60()
    {
        if (pData != aStorage)
        {
            if (pData)
                Free_140791650(pData);
            pData = nullptr;
        }
    }
};

struct FileSystem_140791650
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual Path_140791650 Resolve(const Path_140791650& tPath, int nMode, Path_140791650* pRoot);
};

// 0x0000000140791650
bool sub_0000000140791650(FileSystem_140791650* pThis, const Path_140791650& tPath, bool bFullPath)
{
    Path_140791650 tRoot;
    Path_140791650 tFull = bFullPath ? tPath : pThis->Resolve(tPath, 2, &tRoot);
    WidePath_140776F60 tWide(tFull.GetText());
    return DeleteFileW(tWide.pData) != 0;
}
