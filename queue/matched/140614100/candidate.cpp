// iblis: std:c++17
#include <atomic>
#include <new>
extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*Realloc_0000000141041C90)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000141041C90 g_0000000141DE7260;   // 0x0000000141DE7260
void* sub_00000001407E2E00(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2E00
extern int g_0000000141D38140;   // 0x0000000141D38140
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
// The characters of a shared text, after their count and length. The count is a std::atomic<int>: the original changes it
// with lock inc [p+8] and lock xadd [p+8].
struct Shared_0000000140614050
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
        if (g_0000000141DE7278)
            g_0000000141DE7278(this, 0);
        else
            sub_00000001407E3030(this, 0);
    }
    __forceinline void Release()
    {
        if ((*(std::atomic<int>*)&nRefs)-- == 1)
        {
            Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(this, 0);
            else
                sub_00000001407E3030(this, 0);
        }
    }
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00
};
__declspec(noalias) void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

struct String_1407E4900;
String_1407E4900* sub_00000001407E4900(String_1407E4900* pString, const char* pText);   // 0x00000001407E4900

// Holds a counted object.
struct Ref_140614100
{
    Shared_0000000140614050* pShared;       // 0x00

    __forceinline Ref_140614100() {}
    __forceinline Ref_140614100(const Ref_140614100& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~Ref_140614100()
    {
        Shared_0000000140614050* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
    __forceinline Shared_0000000140614050* operator->() const { return pShared; }
};

// A shared text.
struct Text_140614100
{
    Ref_140614100 tRef;                     // 0x00

    __forceinline Text_140614100() {}
    __forceinline Text_140614100(const Text_140614100& t) : tRef(t.tRef) {}
    __forceinline Text_140614100(Text_140614100&& t)
    {
        tRef.pShared = t.tRef.pShared;
        t.tRef.pShared = nullptr;
        sub_000000014061D0E0((SharedRef_0000000140614050*)&t, nullptr);
    }

    __forceinline const char* Data() const { return tRef.pShared ? tRef->Data() : nullptr; }
    __forceinline unsigned int Length() const { return tRef.pShared ? tRef->Length() : 0; }
    __forceinline Text_140614100& operator=(Text_140614100 t)
    {
        Shared_0000000140614050* pOld = tRef.pShared;
        tRef.pShared = t.tRef.pShared;
        t.tRef.pShared = pOld;
        sub_000000014061D0E0((SharedRef_0000000140614050*)&t, nullptr);
        return *this;
    }
};

// Characters that need not end in a zero.
struct TextView_141083170
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08

    __forceinline TextView_141083170() : pText(nullptr), nLength(0) {}
    __forceinline TextView_141083170(const char* p, unsigned int n) : pText(p), nLength(n) {}
    __forceinline TextView_141083170(const Text_140614100& t) : pText(t.Data()), nLength(t.Length()) {}
    __declspec(noalias) Text_140614100 ToText() const;   // 0x00000001407E3130
};
__forceinline Text_140614100 Make(const char* pText)
{
    Text_140614100 t;
    return Text_140614100(static_cast<Text_140614100&&>(*(Text_140614100*)sub_00000001407E4900((String_1407E4900*)&t, pText)));
}

// A text that a value goes by.
struct Name_140614100
{
    Shared_0000000140614050* pShared;       // 0x00

    __forceinline Name_140614100(Name_140614100&& t) : pShared(t.pShared) { t.pShared = nullptr; }
    __forceinline Name_140614100(const Text_140614100& t) : pShared(t.tRef.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~Name_140614100()
    {
        Shared_0000000140614050* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
};

struct Index_140614100
{
    int nValue;
};

// A value that a function is given.
struct Given_140614100
{
    Name_140614100 tName;                   // 0x00
    int nType;                              // 0x08
    int nMode;                              // 0x0C
    int n10;                                // 0x10

    __forceinline Given_140614100(const Text_140614100& t, int nNewType) : tName(t), nType(nNewType), nMode(4), n10(0) {}
    __forceinline Given_140614100(Given_140614100&& t) : tName(static_cast<Name_140614100&&>(t.tName)), nType(t.nType), nMode(t.nMode), n10(t.n10) {}
};

// A value that a function gives back, with its index.
struct Value_140614100
{
    Name_140614100 tName;                   // 0x00
    int nType;                              // 0x08
    int nMode;                              // 0x0C
    int n10;                                // 0x10
    Index_140614100 nIndex;                 // 0x14

    __forceinline Value_140614100(Value_140614100&& t) : tName(static_cast<Name_140614100&&>(t.tName)), nType(t.nType), nMode(t.nMode), n10(t.n10), nIndex(t.nIndex) {}
    __forceinline Value_140614100(const Text_140614100& t, int nNewType, Index_140614100 nNewIndex) : tName(t), nType(nNewType), nMode(4), n10(0), nIndex(nNewIndex) {}
};
struct Place_140614100 {};
inline void* operator new(unsigned long long, void* pWhere, Place_140614100) noexcept { return pWhere; }
__forceinline void* Reallocate(void* pMemory, unsigned long long nSize)
{
    if (!nSize)
    {
        if (pMemory)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pMemory, (int)nSize);
            else
                sub_00000001407E3030(pMemory, (int)nSize);
        }
        return nullptr;
    }
    if (g_0000000141DE7260)
        return g_0000000141DE7260(pMemory, nSize, 8, 0);
    return sub_00000001407E2E00(pMemory, nSize, 8, 0);
}
template<class Item> struct Values_140614100
{
    Item* pValues;                       // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline Values_140614100() : pValues(nullptr), nCount(0), nCapacity(0) {}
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
struct Declaration_140614100
{
    Text_140614100 tName;                           // 0x00
    int nFlags;                             // 0x08
    int nKind;                              // 0x0C
    int n10;                                // 0x10
    int n14;                                // 0x14
    Values_140614100<Given_140614100> tGiven;                    // 0x18
    Values_140614100<Value_140614100> tTaken;                    // 0x28

    __forceinline Declaration_140614100() : tName(TextView_141083170().ToText()), nKind(0), n10(0), n14(0) {}
    __declspec(noalias) ~Declaration_140614100();   // 0x00000001407E31D0
    __declspec(noalias) Text_140614100 GetSignature() const;   // 0x00000001407E3510
};

// The signature of a declared function: its name, and the types it takes and gives.
union HeldText_140614100
{
    Text_140614100 tText;
    long long nAddress;

    __forceinline HeldText_140614100(const Declaration_140614100& tDeclaration) : tText(tDeclaration.GetSignature()) {}
    __forceinline ~HeldText_140614100() { tText.~Text_140614100(); }
};

struct SharedPtr_141083170
{
    Shared_0000000140614050* p;

    __forceinline SharedPtr_141083170() : p(nullptr) {}
    __forceinline ~SharedPtr_141083170()
    {
        Shared_0000000140614050* pOld = p;
        if (pOld)
            pOld->Release();
    }
};
struct Symbol_141083170
{
    void* p00;                              // 0x00
    int n08;                                // 0x08

    __forceinline Symbol_141083170() : p00(nullptr), n08(0) {}
};

// A function's name as the linker of the scripts writes it, and the symbol that belongs to it.
struct Mangled_141083170
{
    char szText[0x100];                     // 0x000
    SharedPtr_141083170 pLong;                      // 0x100: instead of the array when that is too small
    Symbol_141083170 tSymbol;                       // 0x108

    __forceinline Mangled_141083170() {}
};
bool sub_00000001407E3D30(Mangled_141083170* pOut, const TextView_141083170* pScope, const TextView_141083170* pName);   // 0x00000001407E3D30

// The two pieces of code of a built-in function: one that takes its arguments from the script's streams and calls the other.
struct Binding_141083170
{
    void* pUnpack;                          // 0x00
    void* pFunction;                        // 0x08
    int nIndex;                             // 0x10
};
struct Table_1407E7620;
extern Table_1407E7620* g_0000000141DE7250;   // 0x0000000141DE7250
char sub_00000001407E3B20(Table_1407E7620* pTable, const Symbol_141083170* pSymbol, const Binding_141083170* pBinding);   // 0x00000001407E3B20

struct Args_14061D950;
typedef void (*Callback_14061D950)(void* a, void* b, void* c, void* d, void* e);
void sub_000000014061D950(Args_14061D950* pArgs, void* pUnused, Callback_14061D950 pfnCallback);   // 0x000000014061D950
void sub_00000001406482B0();   // 0x00000001406482B0

__forceinline bool Link(const TextView_141083170& tScope, const TextView_141083170& tName, const Binding_141083170& tBinding)
{
    Mangled_141083170 tMangled;
    if (!sub_00000001407E3D30(&tMangled, &tScope, &tName))
        return false;
    return sub_00000001407E3B20(g_0000000141DE7250, &tMangled.tSymbol, &tBinding) != 0;
}

// Declares the function "vvLinearWorldPhysicsExplosion_SI" of the visual effects' scripts and gives their compiler its code.
// 0x0000000140614100
void sub_0000000140614100()
{
    Declaration_140614100 tDeclaration;
    tDeclaration.tName = Make("vvLinearWorldPhysicsExplosion_SI");
    tDeclaration.nFlags = 0xA0;
    tDeclaration.n10 = 1;
    tDeclaration.tGiven.Add(Given_140614100(Make("WorldPosition"), 11));
    tDeclaration.tGiven.Add(Given_140614100(Make("Forward"), 11));
    tDeclaration.tGiven.Add(Given_140614100(Make("Radius"), 9));
    tDeclaration.tGiven.Add(Given_140614100(Make("Magnitude"), 9));
    tDeclaration.tTaken.Add(Value_140614100(Make("WorldPosition"), 11, *(const Index_140614100*)&g_0000000141D38140));
    HeldText_140614100 tSignature(tDeclaration);
    Link(TextView_141083170(g_00000001415F6C40, 0), TextView_141083170(tSignature.tText), Binding_141083170{ (void*)&sub_000000014061D950, (void*)&sub_00000001406482B0, g_0000000141D38140 });
}
