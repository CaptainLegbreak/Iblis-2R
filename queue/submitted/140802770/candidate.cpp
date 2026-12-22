// Deletes the file a path names: resolves the path through the file system unless it is already a full one, turns it
// into UTF-16 and calls DeleteFileW.
#include <atomic>
#include <intrin.h>
#include <intrin.h>

extern "C" __declspec(dllimport) int __stdcall DeleteFileW(const wchar_t* pszPath);

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;      // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags); // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140802770(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

// Reference-counted text: a negative length word means the characters are on the heap.
struct SharedText_140802770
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

struct Path_140802770
{
    SharedText_140802770* pShared; // 0x00

    Path_140802770()
        : pShared(nullptr)
    {
    }
    Path_140802770(const Path_140802770& other)
        : pShared(other.pShared)
    {
        if (pShared)
            ((*(std::atomic<int>*)(&pShared->nRefs))++ + 1);
    }
    __forceinline ~Path_140802770()
    {
        SharedText_140802770* pLast = pShared;
        if (pLast && ((*(std::atomic<int>*)(&pLast->nRefs))-- - 1) == 0)
        {
            pLast->Destroy(0);
            Free_140802770(pLast);
        }
    }

    const char* GetText() const
    {
        return pShared ? pShared->GetText() : nullptr;
    }
};

struct WidePath_1407E8080
{
    wchar_t* pData;          // 0x000
    wchar_t aStorage[0x200]; // 0x008

    WidePath_1407E8080(const char* pszText); // 0x00000001407E8080
    __forceinline ~WidePath_1407E8080()
    {
        if (pData != aStorage)
        {
            if (pData)
                Free_140802770(pData);
            pData = nullptr;
        }
    }
};

struct FileSystem_140802770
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
    virtual Path_140802770 Resolve(const Path_140802770& tPath, int nMode, Path_140802770* pRoot);
};

// 0x0000000140802770
bool sub_0000000140802770(FileSystem_140802770* pThis, const Path_140802770& tPath, bool bFullPath)
{
    Path_140802770 tRoot;
    Path_140802770 tFull = bFullPath ? tPath : pThis->Resolve(tPath, 2, &tRoot);
    WidePath_1407E8080 tWide(tFull.GetText());
    return DeleteFileW(tWide.pData) != 0;
}
