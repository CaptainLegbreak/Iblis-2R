// iblis: std:c++17
#include <atomic>
#include <new>
extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*Realloc_0000000140FBD9C0)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000140FBD9C0 g_0000000141CF8050;   // 0x0000000141CF8050
void* sub_0000000140771CE0(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771CE0
extern int g_0000000141C48F60;   // 0x0000000141C48F60
// The characters of a shared text, after their count and length. The count is a std::atomic<int>: the original changes it
// with lock inc [p+8] and lock xadd [p+8].
struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them

    __forceinline const char* Data() const
    {
        const char* sz = aText;
        if (nLength >= 0)
            return sz;
        return *(const char* const*)sz;
    }
    __forceinline unsigned int Length() const { return nLength & 0x3FFFFFFF; }
    __forceinline void AddRef() { ++*(std::atomic<int>*)&nRefs; }
    __forceinline void Free()
    {
        Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(this, 0);
        else
            sub_0000000140771F10(this, 0);
    }
    __forceinline void Release()
    {
        if ((*(std::atomic<int>*)&nRefs)-- == 1)
        {
            Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(this, 0);
            else
                sub_0000000140771F10(this, 0);
        }
    }
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
__declspec(noalias) void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780

struct String_1407737E0;
String_1407737E0* sub_00000001407737E0(String_1407737E0* pString, const char* pText);   // 0x00000001407737E0

// Holds a counted object.
struct Ref_1407E7730
{
    Shared_00000001405A5060* pShared;       // 0x00

    __forceinline Ref_1407E7730() {}
    __forceinline Ref_1407E7730(const Ref_1407E7730& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~Ref_1407E7730()
    {
        Shared_00000001405A5060* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
    __forceinline Shared_00000001405A5060* operator->() const { return pShared; }
};

// A shared text.
struct Text_1407E7730
{
    Ref_1407E7730 tRef;                     // 0x00

    __forceinline Text_1407E7730() {}
    __forceinline Text_1407E7730(const Text_1407E7730& t) : tRef(t.tRef) {}
    __forceinline Text_1407E7730(Text_1407E7730&& t)
    {
        tRef.pShared = t.tRef.pShared;
        t.tRef.pShared = nullptr;
        sub_00000001405AD780((SharedRef_00000001405A5060*)&t, nullptr);
    }

    __forceinline const char* Data() const { return tRef.pShared ? tRef->Data() : nullptr; }
    __forceinline unsigned int Length() const { return tRef.pShared ? tRef->Length() : 0; }
    __forceinline Text_1407E7730& operator=(Text_1407E7730 t)
    {
        Shared_00000001405A5060* pOld = tRef.pShared;
        tRef.pShared = t.tRef.pShared;
        t.tRef.pShared = pOld;
        sub_00000001405AD780((SharedRef_00000001405A5060*)&t, nullptr);
        return *this;
    }
};

// Characters that need not end in a zero.
struct TextView_140FFEEA0
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08

    __forceinline TextView_140FFEEA0() : pText(nullptr), nLength(0) {}
    __forceinline TextView_140FFEEA0(const char* p, unsigned int n) : pText(p), nLength(n) {}
    __forceinline TextView_140FFEEA0(const Text_1407E7730& t) : pText(t.Data()), nLength(t.Length()) {}
    __declspec(noalias) Text_1407E7730 ToText() const;   // 0x0000000140772010
};
__forceinline Text_1407E7730 Make(const char* pText)
{
    Text_1407E7730 t;
    return Text_1407E7730(static_cast<Text_1407E7730&&>(*(Text_1407E7730*)sub_00000001407737E0((String_1407737E0*)&t, pText)));
}

// A text that a value goes by.
struct Name_1407E7730
{
    Shared_00000001405A5060* pShared;       // 0x00

    __forceinline Name_1407E7730(Name_1407E7730&& t) : pShared(t.pShared) { t.pShared = nullptr; }
    __forceinline Name_1407E7730(const Text_1407E7730& t) : pShared(t.tRef.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~Name_1407E7730()
    {
        Shared_00000001405A5060* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
};

struct Index_1407E7730
{
    int nValue;
};

// A value that a function is given.
struct Given_1407E7730
{
    Name_1407E7730 tName;                   // 0x00
    int nType;                              // 0x08
    int nMode;                              // 0x0C
    int n10;                                // 0x10

    __forceinline Given_1407E7730(const Text_1407E7730& t, int nNewType) : tName(t), nType(nNewType), nMode(4), n10(0) {}
    __forceinline Given_1407E7730(Given_1407E7730&& t) : tName(static_cast<Name_1407E7730&&>(t.tName)), nType(t.nType), nMode(t.nMode), n10(t.n10) {}
};

// A value that a function gives back, with its index.
struct Value_1407E7730
{
    Name_1407E7730 tName;                   // 0x00
    int nType;                              // 0x08
    int nMode;                              // 0x0C
    int n10;                                // 0x10
    Index_1407E7730 nIndex;                 // 0x14

    __forceinline Value_1407E7730(Value_1407E7730&& t) : tName(static_cast<Name_1407E7730&&>(t.tName)), nType(t.nType), nMode(t.nMode), n10(t.n10), nIndex(t.nIndex) {}
    __forceinline Value_1407E7730(const Text_1407E7730& t, int nNewType, Index_1407E7730 nNewIndex) : tName(t), nType(nNewType), nMode(4), n10(0), nIndex(nNewIndex) {}
};
struct Place_1407E7730 {};
inline void* operator new(unsigned long long, void* pWhere, Place_1407E7730) noexcept { return pWhere; }
__forceinline void* Reallocate(void* pMemory, unsigned long long nSize)
{
    if (!nSize)
    {
        if (pMemory)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pMemory, (int)nSize);
            else
                sub_0000000140771F10(pMemory, (int)nSize);
        }
        return nullptr;
    }
    if (g_0000000141CF8050)
        return g_0000000141CF8050(pMemory, nSize, 8, 0);
    return sub_0000000140771CE0(pMemory, nSize, 8, 0);
}
template<class Item> struct Values_1407E7730
{
    Item* pValues;                       // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline Values_1407E7730() : pValues(nullptr), nCount(0), nCapacity(0) {}
    __forceinline bool SetCapacity(unsigned int nWanted)
    {
        void* pNew = Reallocate(pValues, (unsigned long long)nWanted * sizeof(Item));
        if (pNew)
        {
            pValues = (Item*)pNew;
            nCapacity = nWanted;
        }
        return pNew != nullptr;
    }
    __forceinline bool Grow(unsigned int nNewSize)
    {
        unsigned int nGrow;
        if (!nNewSize)
            nGrow = nNewSize + 8;
        else
        {
            nGrow = nNewSize + 8 + (nNewSize >> 1);
            if (nGrow < nNewSize)
                return false;
        }
        return SetCapacity(nGrow);
    }
    __forceinline bool Add(Item&& t)
    {
        const unsigned int nOld = nCount;
        int nOk = 1;
        if (nOld >= nCapacity)
            nOk = Grow(nOld + 1);
        if (nOk)
            goto Store;
        return false;
    Store:
        {
            ++nCount;
            Item* pSlot = &pValues[nOld];
            if (pSlot)
                new (pSlot) Item(static_cast<Item&&>(t));
        }
        return true;
    }
};

// What a function of the scripts is called, takes and gives.
struct Declaration_1407E7730
{
    Text_1407E7730 tName;                           // 0x00
    int nFlags;                             // 0x08
    int nKind;                              // 0x0C
    int n10;                                // 0x10
    int n14;                                // 0x14
    Values_1407E7730<Given_1407E7730> tGiven;                    // 0x18
    Values_1407E7730<Value_1407E7730> tTaken;                    // 0x28

    __forceinline Declaration_1407E7730() : tName(TextView_140FFEEA0().ToText()), nKind(0), n10(0), n14(0) {}
    __declspec(noalias) ~Declaration_1407E7730();   // 0x00000001407720B0
    __declspec(noalias) Text_1407E7730 GetSignature() const;   // 0x00000001407723F0
};

// The signature of a declared function: its name, and the types it takes and gives.
union HeldText_1407E7730
{
    Text_1407E7730 tText;
    long long nAddress;

    __forceinline HeldText_1407E7730(const Declaration_1407E7730& tDeclaration) : tText(tDeclaration.GetSignature()) {}
    __forceinline ~HeldText_1407E7730() { tText.~Text_1407E7730(); }
};

struct SharedPtr_140FFEEA0
{
    Shared_00000001405A5060* p;

    __forceinline SharedPtr_140FFEEA0() : p(nullptr) {}
    __forceinline ~SharedPtr_140FFEEA0()
    {
        Shared_00000001405A5060* pOld = p;
        if (pOld)
            pOld->Release();
    }
};
struct Symbol_140FFEEA0
{
    void* p00;                              // 0x00
    int n08;                                // 0x08

    __forceinline Symbol_140FFEEA0() : p00(nullptr), n08(0) {}
};

// A function's name as the linker of the scripts writes it, and the symbol that belongs to it.
struct Mangled_140FFEEA0
{
    char szText[0x100];                     // 0x000
    SharedPtr_140FFEEA0 pLong;                      // 0x100: instead of the array when that is too small
    Symbol_140FFEEA0 tSymbol;                       // 0x108

    __forceinline Mangled_140FFEEA0() {}
};
bool sub_0000000140772C10(Mangled_140FFEEA0* pOut, const TextView_140FFEEA0* pScope, const TextView_140FFEEA0* pName);   // 0x0000000140772C10

// The two pieces of code of a built-in function: one that takes its arguments from the script's streams and calls the other.
struct Binding_140FFEEA0
{
    void* pUnpack;                          // 0x00
    void* pFunction;                        // 0x08
    int nIndex;                             // 0x10
};
struct Table_140776500;
extern Table_140776500* g_0000000141CF8038;   // 0x0000000141CF8038
char sub_0000000140772A00(Table_140776500* pTable, const Symbol_140FFEEA0* pSymbol, const Binding_140FFEEA0* pBinding);   // 0x0000000140772A00

struct Call_140845750;
typedef void (*Handler_140845750)(void* pContext, void* pCode, void* pData, void* pSize, void* pUser, void* pResult);
void sub_0000000140845750(Call_140845750* pCall, void* pUnused, Handler_140845750 pHandler);   // 0x0000000140845750
void sub_0000000140911530();   // 0x0000000140911530

__forceinline bool Link(const TextView_140FFEEA0& tScope, const TextView_140FFEEA0& tName, const Binding_140FFEEA0& tBinding)
{
    Mangled_140FFEEA0 tMangled;
    if (!sub_0000000140772C10(&tMangled, &tScope, &tName))
        return false;
    return sub_0000000140772A00(g_0000000141CF8038, &tMangled.tSymbol, &tBinding) != 0;
}

// Declares the function "vvUpdateTeleportLight_SI" of the visual effects' scripts and gives their compiler its code.
// 0x00000001407E7730
void sub_00000001407E7730()
{
    Declaration_1407E7730 tDeclaration;
    tDeclaration.tName = Make("vvUpdateTeleportLight_SI");
    tDeclaration.nFlags = 0xA0;
    tDeclaration.nKind = 8;
    tDeclaration.tGiven.Add(Given_1407E7730(Make("UIDHandle"), 6));
    tDeclaration.tGiven.Add(Given_1407E7730(Make("IsDead"), 1));
    tDeclaration.tGiven.Add(Given_1407E7730(Make("HasOverlay"), 1));
    tDeclaration.tGiven.Add(Given_1407E7730(Make("TeleportPosition"), 11));
    tDeclaration.tTaken.Add(Value_1407E7730(Make("FinalPosition"), 11, *(const Index_1407E7730*)&g_0000000141C48F60));
    HeldText_1407E7730 tSignature(tDeclaration);
    Link(TextView_140FFEEA0("", 0), TextView_140FFEEA0(tSignature.tText), Binding_140FFEEA0{ (void*)&sub_0000000140845750, (void*)&sub_0000000140911530, g_0000000141C48F60 });
}
