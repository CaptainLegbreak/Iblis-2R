// iblis: std:c++17
#include <atomic>

typedef void* (*AllocHook_140F5DEE0)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140F5DEE0 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called, without the retry function, since it stands in for the hook
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

template <class T> __forceinline T&& Move(T&& t) { return (T&&)t; }
__forceinline void* Allocate(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}

// Counted objects. The count is a std::atomic<int>: the original changes it with lock inc [p+8] and lock xadd [p+8].
struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C

    __forceinline void AddRef() { ++*(std::atomic<int>*)&nRefs; }
    __forceinline bool Drop() { return (*(std::atomic<int>*)&nRefs)-- == 1; }
    __forceinline void Kill()
    {
        Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(this, 0);
        else
            sub_0000000140771F10(this, 0);
    }
    __forceinline void Release() { if (Drop()) Kill(); }
};
// The characters of a shared text.
struct TextData_140F5DEE0 : Shared_00000001405A5060
{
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
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
struct Ref;
__declspec(noalias) void sub_0000000140773EC0(Ref* pString);   // 0x0000000140773EC0
struct String_140773B60;
__declspec(noalias) void sub_0000000140773B60(String_140773B60** pString);   // 0x0000000140773B60
void sub_000000014077F210(char* pPath);   // 0x000000014077F210
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
__declspec(noalias) void sub_0000000140773F70(SharedRef_00000001405A5060* pRef, const char* pText, unsigned int nLength);   // 0x0000000140773F70

typedef union __declspec(intrin_type) __declspec(align(16)) __m128i
{
    char m128i_i8[16];
    int m128i_i32[4];
    long long m128i_i64[2];
} __m128i;
extern "C" __m128i _mm_setzero_si128();
extern "C" __m128i _mm_cmpeq_epi8(__m128i vLeft, __m128i vRight);
extern "C" int _mm_movemask_epi8(__m128i vValue);
extern "C" unsigned char _BitScanForward(unsigned long* pIndex, unsigned long nMask);
#pragma intrinsic(_BitScanForward)

// The number of characters before the null, sixteen at a time.
static inline int StringLength_140F5DEE0(const char* pText)
{
    const __m128i* pBlock = (const __m128i*)((unsigned long long)pText & ~15ull);
    unsigned long nIndex;
    unsigned long long nShift = (unsigned long long)pText & 15;
    __m128i vZero = _mm_setzero_si128();
    unsigned int nMask = ((unsigned int)_mm_movemask_epi8(_mm_cmpeq_epi8(vZero, *pBlock)) >> (int)nShift) << (int)nShift;
    if (!_BitScanForward(&nIndex, nMask))
    {
        do
        {
            ++pBlock;
            nMask = _mm_movemask_epi8(_mm_cmpeq_epi8(vZero, *pBlock));
        } while (!nMask);
        unsigned long nLast;
        nIndex = !_BitScanForward(&nLast, nMask) ? 32 : nLast;
    }
    return (int)((unsigned int)(unsigned long long)pBlock - (unsigned int)(unsigned long long)pText) + nIndex;
}
// Characters and their number.
struct StringView_1407722F0
{
    const char* pData;                      // 0x00
    int nLength;                            // 0x08

    __forceinline StringView_1407722F0(const char* sz) : pData(sz) { nLength = StringLength_140F5DEE0(pData); }
};

// A shared text.
struct TextRef_140F5DEE0
{
    TextData_140F5DEE0* pShared;            // 0x00

    __forceinline TextRef_140F5DEE0() : pShared(nullptr) {}
    __forceinline TextRef_140F5DEE0(TextData_140F5DEE0* p, int) : pShared(p) { if (pShared) pShared->AddRef(); }
    __forceinline TextRef_140F5DEE0(const TextRef_140F5DEE0& t) : pShared(t.pShared)
    {
        if (t.pShared)
            t.pShared->AddRef();
    }
    __forceinline ~TextRef_140F5DEE0()
    {
        TextData_140F5DEE0* const p = pShared;
        if (p && p->Drop())
            pShared->Kill();
    }
    __forceinline void Acquire(const TextRef_140F5DEE0& t)
    {
        if (t.pShared)
            t.pShared->AddRef();
        pShared = t.pShared;
    }
    __forceinline void Clear() { sub_00000001405AD780((SharedRef_00000001405A5060*)this, nullptr); }
    __forceinline void Swap(TextRef_140F5DEE0& t) { TextData_140F5DEE0* const p = pShared; pShared = t.pShared; t.pShared = p; }
};
struct Text_140F5DEE0
{
    TextRef_140F5DEE0 tRef;                 // 0x00

    __forceinline Text_140F5DEE0() {}
    __forceinline Text_140F5DEE0(const struct String_14078B7F0& t);
    __forceinline Text_140F5DEE0(const Text_140F5DEE0& t, int) { tRef.Acquire(t.tRef); }
    __forceinline Text_140F5DEE0(const Text_140F5DEE0& t) : tRef(t.tRef) {}
    __forceinline Text_140F5DEE0 Copy() const { return *this; }
    __forceinline Text_140F5DEE0 Copy2() const { Text_140F5DEE0 c(*this); return c; }
    __forceinline Text_140F5DEE0(Text_140F5DEE0&& t) { tRef.Swap(t.tRef); t.tRef.Clear(); }
    __forceinline Text_140F5DEE0& operator=(Text_140F5DEE0&& t) { tRef.Swap(t.tRef); t.tRef.Clear(); return *this; }
    __forceinline const char* Data() const { return tRef.pShared ? tRef.pShared->Data() : nullptr; }
    __forceinline unsigned int Length() const { return tRef.pShared ? tRef.pShared->nLength & 0x3FFFFFFF : 0; }
    __forceinline bool IsEmpty() const { const char* sz = Data(); return !sz || !*sz; }
    __forceinline bool HasText() const { const char* sz = Data(); return sz && *sz; }
    __forceinline bool HasText2() const { if (!tRef.pShared) return false; const char* sz = tRef.pShared->Data(); return sz && *sz; }
    __forceinline char* Writable()
    {
        if (tRef.pShared == nullptr)
            return nullptr;
        sub_0000000140773EC0((Ref*)this);
        return (char*)tRef.pShared->Data();
    }
    __forceinline void Append(const StringView_1407722F0& t) { sub_0000000140773F70((SharedRef_00000001405A5060*)this, t.pData, t.nLength); }
    __forceinline Text_140F5DEE0 operator+(const char* sz) const
    {
        Text_140F5DEE0 t(*this);
        t.Append(StringView_1407722F0(sz));
        return t;
    }
};
// A text of its own.
struct String_14078B7F0
{
    Text_140F5DEE0* Text() { return (Text_140F5DEE0*)this; }
    const Text_140F5DEE0& Text() const { return *(const Text_140F5DEE0*)this; }
    TextData_140F5DEE0* pShared;            // 0x00

    __forceinline String_14078B7F0(const Text_140F5DEE0& t) { TextData_140F5DEE0* const p = t.tRef.pShared; pShared = p; if (p) p->AddRef(); }
    __forceinline const char* Data() const { return pShared ? pShared->Data() : nullptr; }
    __forceinline const char* Data2() const { if (!pShared) return nullptr; return pShared->Data(); }
    __forceinline bool HasText() const { const char* const sz = Data(); return sz && *sz; }
    __forceinline bool HasText2() const { const char* const sz = Data2(); return sz && *sz; }
    __forceinline bool IsEmpty2() const { const char* const sz = Data2(); return !sz || !*sz; }
    __forceinline bool IsEmpty3() const { if (!pShared) return true; const char* const sz = pShared->Data(); return !sz || !*sz; }
    __forceinline String_14078B7F0(Text_140F5DEE0&& t) : pShared(t.tRef.pShared) { t.tRef.pShared = nullptr; }
    struct Copy {};
    __forceinline String_14078B7F0(const Text_140F5DEE0& t, Copy) { TextData_140F5DEE0* const p = t.tRef.pShared; pShared = p; if (p) p->AddRef(); }
    __forceinline ~String_14078B7F0() { if (pShared) pShared->Release(); }
};
__forceinline Text_140F5DEE0::Text_140F5DEE0(const String_14078B7F0& t) : tRef(t.pShared, 0) {}
// Part of a text.
struct Slice_140F5DEE0
{
    Text_140F5DEE0 tText;                   // 0x00
    unsigned long long nStart;              // 0x08
    unsigned int nLength;                   // 0x10

    __forceinline Slice_140F5DEE0(const Text_140F5DEE0& t) { TextData_140F5DEE0* c; TextData_140F5DEE0* r = t.tRef.pShared; c = r; if (r) { r->AddRef(); r = t.tRef.pShared; } tText.tRef.pShared = c; nStart = 0; nLength = r ? r->nLength & 0x3FFFFFFF : 0; }
    __forceinline void Set(unsigned long long nFrom, unsigned int n) { nStart = nFrom; nLength = n; }
    __forceinline Slice_140F5DEE0(Slice_140F5DEE0&& t) : tText((Text_140F5DEE0&&)t.tText), nStart(t.nStart), nLength(t.nLength) {}
};
// Cuts a path's extension off.
__forceinline void CutExtension(Text_140F5DEE0& tPath)
{
    sub_000000014077F210(tPath.Writable());
    sub_0000000140773B60((String_140773B60**)&tPath);
}

struct Object_140F021E0
{
    virtual void Unk00();
    virtual void Free();                    // 0x08
    std::atomic<int> nRefs;                 // 0x08

    __forceinline void Release() { if (nRefs-- == 1) Free(); }
};
__forceinline void SwapPointers(Object_140F021E0*& a, Object_140F021E0*& b) { Object_140F021E0* const t = a; a = b; b = t; }
struct Ref_140F021E0
{
    Object_140F021E0* p;                    // 0x00

    __forceinline Ref_140F021E0() : p(nullptr) {}
    __forceinline Ref_140F021E0(const Ref_140F021E0& t) : p(t.p)
    {
        if (p)
            ++p->nRefs;
    }
    __forceinline ~Ref_140F021E0() { if (p) p->Release(); }
    __forceinline void Clear()
    {
        if (Object_140F021E0* const pOld = p)
        {
            p = nullptr;
            pOld->Release();
        }
    }
    __forceinline static void Drop(Object_140F021E0*& r) { if (Object_140F021E0* const o = r) { r = nullptr; o->Release(); } }
    __forceinline void Clear3() { Object_140F021E0* const o = p; if (o) { p = nullptr; if (o->nRefs-- == 1) o->Free(); } }
    __forceinline void Reset() { Object_140F021E0* const o = p; p = nullptr; o->Release(); }
    __forceinline void Assign2(Object_140F021E0* q) { if (p != q) { Object_140F021E0* const o = p; p = q; if (q) ++q->nRefs; if (o) o->Release(); } }
    __forceinline void Assign3(Object_140F021E0* q) { if (p == q) return; if (q) ++q->nRefs; Object_140F021E0* const o = p; p = q; if (o) o->Release(); }
    __forceinline void Assign4(Object_140F021E0* q) { if (p == q) return; Ref_140F021E0 n; n.p = q; if (q) ++q->nRefs; SwapPointers(p, n.p); }
    __forceinline void Set(Object_140F021E0* q) { p = q; }
    __forceinline void Swap4(Ref_140F021E0& t) { Object_140F021E0* const n = t.p; Object_140F021E0* const o = p; p = n; t.p = o; }
    __forceinline Ref_140F021E0 Take() { Ref_140F021E0 r; r.p = p; p = nullptr; return r; }
    __forceinline void ClearOld(Object_140F021E0* pOld) { if (pOld) { p = nullptr; pOld->Release(); } }
    __forceinline void Swap2(Ref_140F021E0& t) { Object_140F021E0* const a = p; Object_140F021E0* const b = t.p; p = b; t.p = a; }
    __forceinline void Swap(Ref_140F021E0& t) { Object_140F021E0* const pNew = t.p; t.p = p; p = pNew; }
    __forceinline Ref_140F021E0& operator=(Ref_140F021E0&& t)
    {
{ Ref_140F021E0 n; n.p = p; p = t.p; t.p = n.p; n.p = nullptr; } { Object_140F021E0* const o = t.p; if (o) { t.p = nullptr; o->Release(); } }
        return *this;
    }
};
struct File_140F021E0 : Shared_00000001405A5060
{
    Ref_140F021E0 sub_0000000140F021E0() const;   // 0x0000000140F021E0
};
template <class T>
struct Ref_140F5DEE0
{
    T* pShared;                             // 0x00

    __forceinline Ref_140F5DEE0() : pShared(nullptr) {}
    __forceinline Ref_140F5DEE0(T* p) : pShared(p) { if (pShared) pShared->AddRef(); }
    __forceinline Ref_140F5DEE0(const Ref_140F5DEE0& t) : pShared(t.pShared) { if (pShared) pShared->AddRef(); }
    __forceinline Ref_140F5DEE0(Ref_140F5DEE0&& t) : pShared(t.pShared) { t.pShared = nullptr; }
    __forceinline ~Ref_140F5DEE0() { if (pShared) pShared->Release(); }
    __forceinline Ref_140F5DEE0& operator=(T* p) { Assign(p); return *this; }
    __forceinline Ref_140F5DEE0& operator=(Ref_140F5DEE0&& t) { T* const pOld = pShared; pShared = t.pShared; t.pShared = pOld; return *this; }
    __forceinline void Swap(Ref_140F5DEE0& t) { T* const pOld = pShared; pShared = t.pShared; t.pShared = pOld; }
    __forceinline void Set(T* p) { if (p) p->AddRef(); T* const pOld = pShared; pShared = p; if (pOld) pOld->Release(); }
    __forceinline bool SetIf(T* q) { if (!q) return false; pShared = q; q->AddRef(); return true; }
    __forceinline bool SetIf2(T* q) { if (q) { pShared = q; q->AddRef(); return true; } return false; }
    __forceinline T* SetIf3(T* q) { if (q) { pShared = q; q->AddRef(); } return q; }
    __forceinline void SetNew(T* q) { pShared = q; q->AddRef(); }
    __forceinline void SetNew2(T* q) { pShared = q; if (q) q->AddRef(); }
    __forceinline Ref_140F5DEE0(T* q, int) : pShared(nullptr) { if (q) { pShared = q; q->AddRef(); } }
    __forceinline Ref_140F5DEE0(T* q, int, int) { pShared = nullptr; if (q) { q->AddRef(); pShared = q; } }
    __forceinline void Set2(T* p) { if (pShared) pShared->Release(); pShared = p; if (pShared) pShared->AddRef(); }
    __forceinline void Assign(T* p)
    {
        if (p == pShared)
            return;
        if (p)
            p->AddRef();
        T* const pOld = pShared;
        pShared = p;
        if (pOld)
            pOld->Release();
    }
};

struct Registry_0000000140F17E50;
struct Ref_0000000140F17E50;
void sub_0000000140EB7530(Registry_0000000140F17E50* pRegistry, Ref_0000000140F17E50* pSource, bool* pbFlag, int* pnAlign);   // 0x0000000140EB7530
struct Loader_140F5DEE0
{
    virtual void Unk00();
    virtual Registry_0000000140F17E50* GetRegistry();   // 0x08
    virtual void Unk10();
    virtual Ref_140F5DEE0<File_140F021E0> Load(const Text_140F5DEE0& tPath, bool b, void* pArg4, void* pArg5);   // 0x18
};
struct Context_140F5DEE0
{
    char aPad00[0x40];
    Loader_140F5DEE0* pLoader;              // 0x40
};
struct Store_140F46D30;
struct Object_140F00330;
Object_140F00330* sub_0000000140F00330(Object_140F00330* pThis);   // 0x0000000140F00330
struct Instance_140F5DEE0 : Shared_00000001405A5060
{
    long nTypeId;                           // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    void* p30;                              // 0x30

    void sub_0000000140F003D0(Object_140F021E0* pData);   // 0x0000000140F003D0
};


struct Context_140F5DEE0;
struct Host_140F5DEE0
{
    char aPad000[0x188];
    Context_140F5DEE0* pContext;            // 0x188
};
struct Middle_140F5DEE0
{
    char aPad00[0x38];
    Host_140F5DEE0* pHost;                  // 0x38
};
struct Owner_140F5DEE0
{
    char aPad00[0x10];
    Middle_140F5DEE0* pMiddle;              // 0x10

    __forceinline Loader_140F5DEE0* Loader() const { return pMiddle->pHost->pContext->pLoader; }
};
// What the animation is made from.
struct Layer_140F5DEE0
{
    char aPad00[0xAC];
    int nAC;                                // 0xAC
    char aPadB0[0x10];
    Text_140F5DEE0 tPath;                   // 0xC0
};
struct Source_140F5DEE0
{
    char aPad000[0x1C0];
    bool b1C0;                              // 0x1C0
    bool b1C1;                              // 0x1C1
    bool b1C2;                              // 0x1C2
};
extern const char g_00000001416CCB38[];   // 0x00000001416CCB38
// The number of a running animation.
struct Id_140F5DEE0
{
    unsigned int nValue;                    // 0x00
};
extern const char g_00000001416CF058[];   // 0x00000001416CF058
// A task: whose it is and where it comes from. Its first word is its table of functions.
struct TaskBase_140F5DEE0
{
    const void* pVtbl;                      // 0x00
    long volatile nRefs;                    // 0x08
    long volatile nWeak;                    // 0x0C
    TaskBase_140F5DEE0* pSelf;              // 0x10
    Owner_140F5DEE0* pOwner;                // 0x18
    Source_140F5DEE0* pSource;              // 0x20
    Id_140F5DEE0 nFirst;                    // 0x28
    int nSecond;                            // 0x2C

    __forceinline TaskBase_140F5DEE0(Owner_140F5DEE0* pOwnerIn, Source_140F5DEE0* pSourceIn, Id_140F5DEE0 nFirstIn, int nSecondIn)
    {
        nRefs = 0;
        nWeak = 0;
        pVtbl = g_00000001416CF058;
        pSelf = this;
        pOwner = pOwnerIn;
        pSource = pSourceIn;
        nFirst = nFirstIn;
        nSecond = nSecondIn;
    }
};
// The task that plays an animation.
struct Task_140F5DEE0 : TaskBase_140F5DEE0
{
    Ref_140F5DEE0<Instance_140F5DEE0> tInstance;   // 0x30
    bool b38;                               // 0x38
    bool b39;                               // 0x39
    bool b3A;                               // 0x3A
    Ref_140F021E0 tData;                    // 0x40

    __forceinline Task_140F5DEE0(Owner_140F5DEE0* pOwnerIn, Source_140F5DEE0* pSourceIn, Id_140F5DEE0 nFirstIn, int nSecondIn)
        : TaskBase_140F5DEE0(pOwnerIn, pSourceIn, nFirstIn, nSecondIn), b38(false), b39(false), b3A(false)
    {
        pVtbl = g_00000001416CCB38;
    }
    __forceinline Instance_140F5DEE0* Table() { pVtbl = g_00000001416CCB38; return nullptr; }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return Allocate(nSize, 8); }
    __forceinline void AddRef() { ((Shared_00000001405A5060*)this)->AddRef(); }
    __forceinline void Release() { ((Shared_00000001405A5060*)this)->Release(); }
    __forceinline void ReadFlags()
    {
        if (pSource)
        {
            b38 = pSource->b1C1;
            b39 = pSource->b1C0;
            b3A = pSource->b1C2;
        }
    }
};
__forceinline Instance_140F5DEE0* NewInstance()
{
    void* const p = Allocate(0x38, 8);
    return p ? (Instance_140F5DEE0*)sub_0000000140F00330((Object_140F00330*)p) : nullptr;
}
__forceinline Text_140F5DEE0 WithExtension(const Text_140F5DEE0& tPath, const char* sz)
{
    Text_140F5DEE0 t(tPath);
    CutExtension(t);
    return t + sz;
}
__forceinline String_14078B7F0 WithExtension2(const Text_140F5DEE0& tPath, const char* sz)
{
    Text_140F5DEE0 t(tPath);
    CutExtension(t);
    String_14078B7F0 r(t);
    r.Text()->Append(StringView_1407722F0(sz));
    return r;
}

__forceinline void SetNull(Registry_0000000140F17E50*& r) { r = nullptr; }
__forceinline void Read(const Owner_140F5DEE0* p, Registry_0000000140F17E50*& r) { r = p->Loader()->GetRegistry(); }
__forceinline void Read(const Owner_140F5DEE0* p, Registry_0000000140F17E50** r) { *r = p->Loader()->GetRegistry(); }
// Makes the task that plays a layer's animation file; nothing when there is no memory for it.
// 0x0000000140F5DEE0
Ref_140F5DEE0<Task_140F5DEE0> sub_0000000140F5DEE0(Owner_140F5DEE0* pOwner, Id_140F5DEE0 tFirst, const Layer_140F5DEE0* pLayer, void* pUnused)
{
    Registry_0000000140F17E50* pRegistry = nullptr;
    if (pOwner)
        pRegistry = pOwner->Loader()->GetRegistry();
    Ref_140F5DEE0<Task_140F5DEE0> tTask(new Task_140F5DEE0(pOwner, nullptr, tFirst, pLayer->nAC));
    if (tTask.pShared)
    {
    }
    else
        return nullptr;
    tTask.pShared->ReadFlags();
    {
        const Ref_140F5DEE0<Instance_140F5DEE0> tNew(NewInstance());
        if (tNew.pShared)
        {
        tTask.pShared->tInstance.Assign(tNew.pShared);
        tTask.pShared->b38 = true;
        tTask.pShared->b39 = true;
        tTask.pShared->b3A = true;
        if (!pLayer->tPath.IsEmpty() && pRegistry)
        {
            bool bFlag = false;
            const String_14078B7F0 tFile = WithExtension2(pLayer->tPath, ".pkan");
            int nAlign = 0x10000;
            sub_0000000140EB7530(pRegistry, (Ref_0000000140F17E50*)&tFile, &bFlag, &nAlign);
            const Ref_140F5DEE0<File_140F021E0> tLoaded = pOwner->Loader()->Load(*(const Text_140F5DEE0*)&tFile, false, nullptr, nullptr);
            if (tLoaded.pShared)
                tTask.pShared->tData = tLoaded.pShared->sub_0000000140F021E0();
        }
        else
            tTask.pShared->tData.Clear();
        tTask.pShared->tInstance.pShared->sub_0000000140F003D0(tTask.pShared->tData.p);
        return tTask;
        }
    }
    return nullptr;
}
