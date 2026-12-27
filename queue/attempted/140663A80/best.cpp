// iblis: std:c++17
// starts FreeType with the game's memory functions, loads the fonts and makes one reference per loaded resource
#include "D2R/Allocator.h"

struct IMemory_140663A80
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_140663A80* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Allocator_1409661F0
{
    void* pUser;                            // 0x00
    void* pAllocate;                        // 0x08
    void* pFree;                            // 0x10
    void* pReallocate;                      // 0x18
};
extern Allocator_1409661F0 g_0000000141E07EE0;   // 0x0000000141E07EE0
extern struct State_1409661F0* g_0000000141E07ED8;   // 0x0000000141E07ED8
void* sub_0000000140660E10(void* unused, int n);   // 0x0000000140660E10
void sub_0000000140660E30();   // 0x0000000140660E30
void sub_0000000140660E50();   // 0x0000000140660E50
// iblis: differs the same function, seen through the types this unit names
int sub_00000001409661F0();   // 0x00000001409661F0
int sub_0000000140965DD0(struct State_1409661F0* library, const struct FT_Module_Class_* clazz);   // 0x0000000140965DD0
// iblis: differs the same function, seen through the types this unit names
extern const struct FT_Module_Class_* const g_000000014157C0E0[];   // 0x000000014157C0E0
struct FT_FaceRec_;
struct FT_Open_Args_
{
    unsigned int flags;                     // 0x00
    const unsigned char* memory_base;       // 0x08
    long memory_size;                       // 0x10
    char* pathname;                         // 0x18
    void* stream;                           // 0x20
    void* driver;                           // 0x28
    int num_params;                         // 0x30
    void* params;                           // 0x38
};
int sub_0000000140964A00(struct State_1409661F0* library, const FT_Open_Args_* args, long face_index, FT_FaceRec_** aface, bool test_mac_extensions);   // 0x0000000140964A00

// A font: its file in memory and its FreeType face.
struct Font_140663A80
{
    unsigned int nSize;                     // 0x00
    void* pData;                            // 0x08
    FT_FaceRec_* pFace;                     // 0x10
};
extern Font_140663A80 g_0000000141E07DD0[11];   // 0x0000000141E07DD0
extern const char* const g_0000000141577A30[11];   // 0x0000000141577A30

struct File_140663A80;
struct FileSystem_140663A80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Close(File_140663A80* pFile);   // 0x10
};
struct File_140663A80
{
    virtual void Slot0();
    virtual bool Read(void* pData, unsigned long long* pSize);   // 0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual unsigned int GetSize();         // 0x30
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual FileSystem_140663A80* GetFileSystem();   // 0x50
};
File_140663A80* sub_0000000140752630(const void* pArg);   // 0x0000000140752630

struct FileAllocator_140663A80
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct FaceAllocator_14065EFB0;
extern FaceAllocator_14065EFB0 g_0000000141998CB8;   // 0x0000000141998CB8

// A font that only some languages have.
struct FontLanguage_140663A80
{
    int nFont;                              // 0x00
    int nLanguage;                          // 0x04
};
struct FontProfile_140663A80
{
    char pad000[0x14C];
    FontLanguage_140663A80 aLanguages[24];  // 0x14C
    int nLanguages;                         // 0x20C

    bool HasFont(int nFont, int nLanguage) const
    {
        bool bListed = false;
        for (long long i = 0; i < nLanguages; ++i)
        {
            if (aLanguages[i].nFont == nFont)
            {
                bListed = true;
                if (aLanguages[i].nLanguage == nLanguage)
                    return true;
            }
        }
        return !bListed;
    }
};
struct Profile_140663A80
{
    char pad000[0x170];
    FontProfile_140663A80* pFonts;          // 0x170
};
struct UI
{
    char pad00[0xC8];
    Profile_140663A80* pProfile;            // 0xC8
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

typedef int (*Fn)(int nLanguage);
extern Fn g_0000000141DEF180;   // 0x0000000141DEF180
extern int g_00000001418FA494;   // 0x00000001418FA494
extern int g_00000001418FAAE4;   // 0x00000001418FAAE4

// Passes a language through the hook when one is installed.
inline int ResolveLanguage_140663A80(int nLanguage)
{
    int nResolved = nLanguage;
    if (g_0000000141DEF180)
        nResolved = g_0000000141DEF180(nLanguage);
    return nResolved != -1 ? nResolved : 0;
}
inline int GetFontLanguage_140663A80()
{
    int nLanguage = g_00000001418FAAE4;
    if (nLanguage == -1)
        nLanguage = ResolveLanguage_140663A80(g_00000001418FA494);
    return ResolveLanguage_140663A80(nLanguage);
}

inline int FT_New_Memory_Face(struct State_1409661F0* library, const unsigned char* file_base, long file_size, long face_index, FT_FaceRec_** aface)
{
    FT_Open_Args_ args;
    if (!file_base)
        return 6;
    args.flags = 1;
    args.memory_base = file_base;
    args.memory_size = file_size;
    args.stream = nullptr;
    return sub_0000000140964A00(library, &args, face_index, aface, true);
}

inline bool ReadFile_140663A80(File_140663A80* pFile, void* pData, unsigned long long nSize)
{
    return pFile->Read(pData, &nSize);
}

inline void LoadFont_140663A80(int nFont, const char* szPath)
{
    Font_140663A80& tFont = g_0000000141E07DD0[nFont];
    tFont.pData = nullptr;
    tFont.pFace = nullptr;
    if (!g_0000000141E076A8->pProfile->pFonts->HasFont(nFont, GetFontLanguage_140663A80()))
        return;
    File_140663A80* pFile = sub_0000000140752630(szPath);
    if (!pFile)
        return;
    const unsigned int nSize = pFile->GetSize();
    tFont.nSize = nSize;
    tFont.pData = ((FileAllocator_140663A80&)g_0000000141998CB8).Allocate(nSize, 4);
    ReadFile_140663A80(pFile, tFont.pData, tFont.nSize);
    pFile->GetFileSystem()->Close(pFile);
    FT_New_Memory_Face(g_0000000141E07ED8, (const unsigned char*)tFont.pData, tFont.nSize, 0, &tFont.pFace);
}

struct Ref_1405F4490
{
    void* pResource = nullptr;              // 0x00
    void* pOwner = nullptr;                 // 0x08

    __forceinline Ref_1405F4490(void* pFrom);
    __forceinline ~Ref_1405F4490();
};
void sub_00000001405F42B0(void* pBuffer, void* pSource, void* pExtra);   // 0x00000001405F42B0
void sub_00000001405F4490(Ref_1405F4490* pThis);   // 0x00000001405F4490
void sub_0000000140666480(void** ppFirst, void** ppLast);   // 0x0000000140666480
__forceinline Ref_1405F4490::Ref_1405F4490(void* pFrom) { sub_00000001405F42B0(this, pFrom, nullptr); }
__forceinline Ref_1405F4490::~Ref_1405F4490() { sub_00000001405F4490(this); }

static __forceinline Ref_1405F4490* Make(void* const& pFrom)
{
    void* const pRaw = GetAllocator()->Allocate(sizeof(Ref_1405F4490), 16);
    if (!pRaw)
        return nullptr;
    return new (pRaw) Ref_1405F4490(pFrom);
}

struct Item_140663A80
{
    Ref_1405F4490* p;                       // 0x00

    __forceinline explicit Item_140663A80(Ref_1405F4490* q) : p(q) {}
    __forceinline Item_140663A80(Item_140663A80&& t) : p(t.Release()) {}
    __forceinline Ref_1405F4490* Release() { Ref_1405F4490* const q = p; p = nullptr; return q; }
    __forceinline ~Item_140663A80()
    {
        if (p)
        {
            p->~Ref_1405F4490();
            GetAllocator()->Free(p);
        }
    }
};
struct Vector_140663A80
{
    Item_140663A80* pData;                          // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void MoveRange(Item_140663A80* p, Item_140663A80* pEnd, Item_140663A80* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140663A80(static_cast<Item_140663A80&&>(*p));
    }
    __forceinline void Clear()
    {
        sub_0000000140666480(reinterpret_cast<void**>(pData), reinterpret_cast<void**>(pData + nSize));
        nSize = 0;
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140663A80* const pNew = static_cast<Item_140663A80*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Item_140663A80), 16));
            MoveRange(pData, pData + nSize, pNew);
            sub_0000000140666480(reinterpret_cast<void**>(pData), reinterpret_cast<void**>(pData + nSize));
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(Item_140663A80&& t)
    {
        const unsigned long long nIndex = &t - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Item_140663A80* const pTo = pData + nSize;
        new (pTo) Item_140663A80(nIndex < nSize ? pData[nIndex].Release() : t.Release());
        ++nSize;
    }
};
static Vector_140663A80 g_000000014199A000;   // 0x000000014199A000
// iblis: differs the same global, seen through the types this unit names

struct Node_140663A80
{
    Node_140663A80* pNext;                          // 0x00
    void* pKey;                             // 0x08
    void* pValue;                           // 0x10
};
struct Iterator_140663A80
{
    Node_140663A80* pNode;
    Node_140663A80** pBucket;
    Node_140663A80** pEnd;

    __forceinline Iterator_140663A80(Node_140663A80** p, Node_140663A80** pLast)
    {
        pNode = *p;
        if (!pNode)
        {
            for (++p; p < pLast; ++p)
            {
                pNode = *p;
                if (pNode)
                    break;
            }
        }
        pBucket = p;
        pEnd = pLast;
    }
    __forceinline void Skip()
    {
        for (++pBucket; pBucket < pEnd; ++pBucket)
        {
            pNode = *pBucket;
            if (pNode)
                break;
        }
    }
    __forceinline Iterator_140663A80& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            Skip();
        return *this;
    }
};
struct Map_140663A80
{
    unsigned long long nBuckets;            // 0x00
    Node_140663A80** pBuckets;                      // 0x08
};
extern Map_140663A80 g_0000000141999F10;   // 0x0000000141999F10

// 0x0000000140663A80
void sub_0000000140663A80()
{
    g_0000000141E07EE0.pUser = nullptr;
    g_0000000141E07EE0.pAllocate = sub_0000000140660E10;
    g_0000000141E07EE0.pFree = sub_0000000140660E30;
    g_0000000141E07EE0.pReallocate = sub_0000000140660E50;
    sub_00000001409661F0();
    struct State_1409661F0* const pLibrary = g_0000000141E07ED8;
    for (const struct FT_Module_Class_* const* p = g_000000014157C0E0; *p; ++p)
        sub_0000000140965DD0(pLibrary, *p);
    for (int n = 0; n < 11; ++n)
        LoadFont_140663A80(n, g_0000000141577A30[n]);
    g_000000014199A000.Clear();
    if (g_0000000141999F10.pBuckets)
    {
        for (Iterator_140663A80 it(g_0000000141999F10.pBuckets, g_0000000141999F10.pBuckets + g_0000000141999F10.nBuckets); it.pNode; ++it)
            g_000000014199A000.PushBack(Item_140663A80(Make(it.pNode->pValue)));
    }
}
