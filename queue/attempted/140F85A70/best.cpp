// iblis: std:c++17
#include <atomic>

typedef void* (*AllocHook_140F85A70)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140F85A70 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called, without the retry function, since it stands in for the hook
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

template <class T> __forceinline T&& Move(T&& t) { return (T&&)t; }
__forceinline void* Allocate(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

// Counted objects. The count is a std::atomic<int>: the original changes it with lock inc [p+8] and lock xadd [p+8].
struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C

    __forceinline void AddRef() { ++*(std::atomic<int>*)&nRefs; }
    __forceinline bool Drop() { return (*(std::atomic<int>*)&nRefs)-- == 1; }
    __forceinline void Kill()
    {
        Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(this, 0);
        else
            sub_00000001407E3030(this, 0);
    }
    __forceinline void Release() { if (Drop()) Kill(); }
};
// The characters of a shared text.
struct TextData_140F85A70 : Shared_0000000140614050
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
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00
};
struct Ref;
__declspec(noalias) void sub_00000001407E4FE0(Ref* pString);   // 0x00000001407E4FE0
struct String_1407E4C80;
__declspec(noalias) void sub_00000001407E4C80(String_1407E4C80** pString);   // 0x00000001407E4C80
void sub_00000001407F0330(char* pPath);   // 0x00000001407F0330
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0
__declspec(noalias) void sub_00000001407E5090(SharedRef_0000000140614050* pRef, const char* pText, unsigned int nLength);   // 0x00000001407E5090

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
static inline int StringLength_140F85A70(const char* pText)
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
struct StringView_1407E3410
{
    const char* pData;                      // 0x00
    int nLength;                            // 0x08

    __forceinline StringView_1407E3410(const char* sz) : pData(sz) { nLength = StringLength_140F85A70(pData); }
};

// A shared text.
struct TextRef_140F85A70
{
    TextData_140F85A70* pShared;            // 0x00

    __forceinline TextRef_140F85A70() : pShared(nullptr) {}
    __forceinline TextRef_140F85A70(TextData_140F85A70* p, int) : pShared(p) { if (pShared) pShared->AddRef(); }
    __forceinline TextRef_140F85A70(const TextRef_140F85A70& t) : pShared(t.pShared)
    {
        if (t.pShared)
            t.pShared->AddRef();
    }
    __forceinline ~TextRef_140F85A70()
    {
        TextData_140F85A70* const p = pShared;
        if (p && p->Drop())
            pShared->Kill();
    }
    __forceinline void Acquire(const TextRef_140F85A70& t)
    {
        if (t.pShared)
            t.pShared->AddRef();
        pShared = t.pShared;
    }
    __forceinline void Clear() { sub_000000014061D0E0((SharedRef_0000000140614050*)this, nullptr); }
    __forceinline void Swap(TextRef_140F85A70& t) { TextData_140F85A70* const p = pShared; pShared = t.pShared; t.pShared = p; }
};
struct Text_140F85A70
{
    TextRef_140F85A70 tRef;                 // 0x00

    __forceinline Text_140F85A70() {}
    __forceinline Text_140F85A70(const struct String_1407FC910& t);
    __forceinline Text_140F85A70(const Text_140F85A70& t, int) { tRef.Acquire(t.tRef); }
    __forceinline Text_140F85A70(const Text_140F85A70& t) : tRef(t.tRef) {}
    __forceinline Text_140F85A70 Copy() const { return *this; }
    __forceinline Text_140F85A70 Copy2() const { Text_140F85A70 c(*this); return c; }
    __forceinline Text_140F85A70(Text_140F85A70&& t) { tRef.Swap(t.tRef); t.tRef.Clear(); }
    __forceinline Text_140F85A70& operator=(Text_140F85A70&& t) { tRef.Swap(t.tRef); t.tRef.Clear(); return *this; }
    __forceinline const char* Data() const { return tRef.pShared ? tRef.pShared->Data() : nullptr; }
    __forceinline unsigned int Length() const { return tRef.pShared ? tRef.pShared->nLength & 0x3FFFFFFF : 0; }
    __forceinline bool IsEmpty() const { const char* sz = Data(); return !sz || !*sz; }
    __forceinline bool HasText() const { const char* sz = Data(); return sz && *sz; }
    __forceinline bool HasText2() const { if (!tRef.pShared) return false; const char* sz = tRef.pShared->Data(); return sz && *sz; }
    __forceinline char* Writable()
    {
        if (tRef.pShared == nullptr)
            return nullptr;
        sub_00000001407E4FE0((Ref*)this);
        return (char*)tRef.pShared->Data();
    }
    __forceinline void Append(const StringView_1407E3410& t) { sub_00000001407E5090((SharedRef_0000000140614050*)this, t.pData, t.nLength); }
    __forceinline Text_140F85A70 operator+(const char* sz) const
    {
        Text_140F85A70 t(*this);
        t.Append(StringView_1407E3410(sz));
        return t;
    }
};
// A text of its own.
struct String_1407FC910
{
    Text_140F85A70* Text() { return (Text_140F85A70*)this; }
    const Text_140F85A70& Text() const { return *(const Text_140F85A70*)this; }
    TextData_140F85A70* pShared;            // 0x00

    __forceinline String_1407FC910(const Text_140F85A70& t) { TextData_140F85A70* const p = t.tRef.pShared; pShared = p; if (p) p->AddRef(); }
    __forceinline const char* Data() const { return pShared ? pShared->Data() : nullptr; }
    __forceinline const char* Data2() const { if (!pShared) return nullptr; return pShared->Data(); }
    __forceinline bool HasText() const { const char* const sz = Data(); return sz && *sz; }
    __forceinline bool HasText2() const { const char* const sz = Data2(); return sz && *sz; }
    __forceinline bool IsEmpty2() const { const char* const sz = Data2(); return !sz || !*sz; }
    __forceinline bool IsEmpty3() const { if (!pShared) return true; const char* const sz = pShared->Data(); return !sz || !*sz; }
    __forceinline ~String_1407FC910() { if (pShared) pShared->Release(); }
};
__forceinline Text_140F85A70::Text_140F85A70(const String_1407FC910& t) : tRef(t.pShared, 0) {}
// Part of a text.
struct Slice_140F85A70
{
    Text_140F85A70 tText;                   // 0x00
    unsigned long long nStart;              // 0x08
    unsigned int nLength;                   // 0x10

    __forceinline Slice_140F85A70(const Text_140F85A70& t) { TextData_140F85A70* c; TextData_140F85A70* r = t.tRef.pShared; c = r; if (r) { r->AddRef(); r = t.tRef.pShared; } tText.tRef.pShared = c; nStart = 0; nLength = r ? r->nLength & 0x3FFFFFFF : 0; }
    __forceinline void Set(unsigned long long nFrom, unsigned int n) { nStart = nFrom; nLength = n; }
    __forceinline Slice_140F85A70(Slice_140F85A70&& t) : tText((Text_140F85A70&&)t.tText), nStart(t.nStart), nLength(t.nLength) {}
};
// Cuts a path's extension off.
__forceinline void CutExtension(Text_140F85A70& tPath)
{
    sub_00000001407F0330(tPath.Writable());
    sub_00000001407E4C80((String_1407E4C80**)&tPath);
}

// The characters of a shared wide text.
struct WideData_140F85A70 : Shared_0000000140614050
{
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    const wchar_t* pHeap;                   // 0x18
    wchar_t aInline[4];                     // 0x20

    __forceinline const wchar_t* Data() const { return nLength >= 0 ? aInline : pHeap; }
};
struct Wide_1407FC910
{
    WideData_140F85A70* pShared;            // 0x00

    __forceinline bool IsEmpty() const { const wchar_t* sz = pShared ? pShared->Data() : nullptr; return !sz || !*sz; }
    String_1407FC910 sub_00000001407FC910() const;   // 0x00000001407FC910
};
class RefObject_00000001415BA4E0;
extern RefObject_00000001415BA4E0* g_0000000141E2AEE0;   // 0x0000000141E2AEE0

// The name of something in one language.
struct Name_140F85A70
{
    Wide_1407FC910 tText;                   // 0x00
    int nLanguage;                          // 0x08
};
// A name in several languages: a small array whose first items are stored in place.
struct Names_140F85A70
{
    unsigned int nCount;                    // 0x00: the top bit says that the items are elsewhere
    Name_140F85A70* pHeap;                  // 0x08, or the items

    __forceinline unsigned int Count() const { return nCount & 0x7FFFFFFF; }
    __forceinline const Name_140F85A70* begin() const
    {
        if ((int)nCount < 0)
            return pHeap;
        return (const Name_140F85A70*)(((unsigned long long)this + 15) & ~7ull);
    }
    __forceinline const Name_140F85A70* end() const { return &begin()[Count()]; }
    __forceinline bool IsEmpty() const
    {
        if (!Count())
            return true;
        for (const Name_140F85A70& t : *this)
        {
            if (!t.tText.IsEmpty())
                return false;
        }
        return true;
    }
    __forceinline bool HasText() const
    {
        if (!Count())
            return false;
        for (const Name_140F85A70& t : *this)
        {
            if (!t.tText.IsEmpty())
                return true;
        }
        return false;
    }
    __forceinline const Wide_1407FC910& Find(int nLanguage) const
    {
        for (const Name_140F85A70& t : *this)
        {
            if (t.nLanguage == nLanguage)
                return t.tText;
        }
        return (const Wide_1407FC910&)g_0000000141E2AEE0;
    }
    __forceinline const Wide_1407FC910& Get() const
    {
        const Wide_1407FC910* p = &Find('eng');
        if (p->IsEmpty())
            p = &begin()->tText;
        return *p;
    }
};

struct Object_140F86510
{
    virtual void Unk00();
    virtual void Free();                    // 0x08
    std::atomic<int> nRefs;                 // 0x08

    __forceinline void Release() { if (nRefs-- == 1) Free(); }
};
__forceinline void SwapPointers(Object_140F86510*& a, Object_140F86510*& b) { Object_140F86510* const t = a; a = b; b = t; }
struct Ref_140F86510
{
    Object_140F86510* p;                    // 0x00

    __forceinline Ref_140F86510() : p(nullptr) {}
    __forceinline Ref_140F86510(const Ref_140F86510& t) : p(t.p)
    {
        if (p)
            ++p->nRefs;
    }
    __forceinline ~Ref_140F86510() { if (p) p->Release(); }
    __forceinline void Clear()
    {
        if (Object_140F86510* const pOld = p)
        {
            p = nullptr;
            pOld->Release();
        }
    }
    __forceinline static void Drop(Object_140F86510*& r) { if (Object_140F86510* const o = r) { r = nullptr; o->Release(); } }
    __forceinline void Clear3() { Object_140F86510* const o = p; if (o) { p = nullptr; if (o->nRefs-- == 1) o->Free(); } }
    __forceinline void Reset() { Object_140F86510* const o = p; p = nullptr; o->Release(); }
    __forceinline void Assign2(Object_140F86510* q) { if (p != q) { Object_140F86510* const o = p; p = q; if (q) ++q->nRefs; if (o) o->Release(); } }
    __forceinline void Assign3(Object_140F86510* q) { if (p == q) return; if (q) ++q->nRefs; Object_140F86510* const o = p; p = q; if (o) o->Release(); }
    __forceinline void Assign4(Object_140F86510* q) { if (p == q) return; Ref_140F86510 n; n.p = q; if (q) ++q->nRefs; SwapPointers(p, n.p); }
    __forceinline void Set(Object_140F86510* q) { p = q; }
    __forceinline void Swap4(Ref_140F86510& t) { Object_140F86510* const n = t.p; Object_140F86510* const o = p; p = n; t.p = o; }
    __forceinline Ref_140F86510 Take() { Ref_140F86510 r; r.p = p; p = nullptr; return r; }
    __forceinline void ClearOld(Object_140F86510* pOld) { if (pOld) { p = nullptr; pOld->Release(); } }
    __forceinline void Swap2(Ref_140F86510& t) { Object_140F86510* const a = p; Object_140F86510* const b = t.p; p = b; t.p = a; }
    __forceinline void Swap(Ref_140F86510& t) { Object_140F86510* const pNew = t.p; t.p = p; p = pNew; }
    __forceinline Ref_140F86510& operator=(Ref_140F86510&& t)
    {
{ Ref_140F86510 n; n.p = p; p = t.p; t.p = n.p; n.p = nullptr; } { Object_140F86510* const o = t.p; if (o) { t.p = nullptr; o->Release(); } }
        return *this;
    }
};
struct File_140F86510 : Shared_0000000140614050
{
    Ref_140F86510 sub_0000000140F86510() const;   // 0x0000000140F86510
};
template <class T>
struct Ref_140F85A70
{
    T* pShared;                             // 0x00

    __forceinline Ref_140F85A70() : pShared(nullptr) {}
    __forceinline Ref_140F85A70(T* p) : pShared(p) { if (pShared) pShared->AddRef(); }
    __forceinline Ref_140F85A70(const Ref_140F85A70& t) : pShared(t.pShared) { if (pShared) pShared->AddRef(); }
    __forceinline Ref_140F85A70(Ref_140F85A70&& t) : pShared(t.pShared) { t.pShared = nullptr; }
    __forceinline ~Ref_140F85A70() { if (pShared) pShared->Release(); }
    __forceinline Ref_140F85A70& operator=(T* p) { Assign(p); return *this; }
    __forceinline Ref_140F85A70& operator=(Ref_140F85A70&& t) { T* const pOld = pShared; pShared = t.pShared; t.pShared = pOld; return *this; }
    __forceinline void Swap(Ref_140F85A70& t) { T* const pOld = pShared; pShared = t.pShared; t.pShared = pOld; }
    __forceinline void Set(T* p) { if (p) p->AddRef(); T* const pOld = pShared; pShared = p; if (pOld) pOld->Release(); }
    __forceinline bool SetIf(T* q) { if (!q) return false; pShared = q; q->AddRef(); return true; }
    __forceinline bool SetIf2(T* q) { if (q) { pShared = q; q->AddRef(); return true; } return false; }
    __forceinline T* SetIf3(T* q) { if (q) { pShared = q; q->AddRef(); } return q; }
    __forceinline void SetNew(T* q) { pShared = q; q->AddRef(); }
    __forceinline void SetNew2(T* q) { pShared = q; if (q) q->AddRef(); }
    __forceinline Ref_140F85A70(T* q, int) : pShared(nullptr) { if (q) { pShared = q; q->AddRef(); } }
    __forceinline Ref_140F85A70(T* q, int, int) { pShared = nullptr; if (q) { q->AddRef(); pShared = q; } }
    __forceinline void Set2(T* p) { if (pShared) pShared->Release(); pShared = p; if (pShared) pShared->AddRef(); }
    __forceinline void Assign(T* p)
    {
        if (pShared == p)
            return;
        if (p)
            p->AddRef();
        T* const pOld = pShared;
        pShared = p;
        if (pOld)
            pOld->Release();
    }
};

struct Registry_0000000140F9C180;
struct Ref_0000000140F9C180;
void sub_0000000140F3B860(Registry_0000000140F9C180* pRegistry, Ref_0000000140F9C180* pSource, bool* pbFlag, int* pnAlign);   // 0x0000000140F3B860
struct Loader_140F85A70
{
    virtual void Unk00();
    virtual Registry_0000000140F9C180* GetRegistry();   // 0x08
    virtual void Unk10();
    virtual Ref_140F85A70<File_140F86510> Load(const Text_140F85A70& tPath, bool b, void* pArg4, void* pArg5);   // 0x18
};
struct Context_140F85A70
{
    char aPad00[0x38];
    Loader_140F85A70* pLoader;              // 0x38
};
struct Store_140FCB000;
struct Object_140F84660;
Object_140F84660* sub_0000000140F84660(Object_140F84660* pThis);   // 0x0000000140F84660
struct Instance_140F85A70 : Shared_0000000140614050
{
    long nTypeId;                           // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    void* p30;                              // 0x30

    void sub_0000000140F84700(Object_140F86510* pData);   // 0x0000000140F84700
};
struct Owner_140F58E60;
void sub_00000001407EC940(Owner_140F58E60* pOwner);   // 0x00000001407EC940

struct Animation_140F85A70
{
    char aPad000[0x48];
    Context_140F85A70* pContext;            // 0x048
    Names_140F85A70 tNames;                 // 0x050
    char aPad060[0x138 - 0x60];
    Ref_140F85A70<Instance_140F85A70> tInstance;   // 0x138
    char aPad140[0x1B8 - 0x140];
    Text_140F85A70 tPath;                   // 0x1B8
    char aPad1C0[0x10];
    Ref_140F86510 tData;                    // 0x1D0
    char a1D8[0x40];                        // 0x1D8
    char a218[0x40];                        // 0x218

    __forceinline static Instance_140F85A70* New()
    {
        void* const p = Allocate(0x38, 8);
        return p ? (Instance_140F85A70*)sub_0000000140F84660((Object_140F84660*)p) : nullptr;
    }
    __forceinline Ref_140F85A70<Instance_140F85A70> GetRef() const
    {
        if (tInstance.pShared)
            return tInstance;
        return Ref_140F85A70<Instance_140F85A70>(New());
    }
    __forceinline Ref_140F85A70<Instance_140F85A70> GetRef2() const { return tInstance.pShared ? tInstance : Ref_140F85A70<Instance_140F85A70>(New()); }
    __forceinline Ref_140F85A70<Instance_140F85A70> GetRef3() const { return tInstance.pShared ? tInstance.pShared : New(); }
    __forceinline Instance_140F85A70* GetInstance2() const { Instance_140F85A70* const q = tInstance.pShared; return q ? q : New(); }
    __forceinline Instance_140F85A70* GetInstance()
    {
        if (tInstance.pShared)
            return tInstance.pShared;
        return New();
    }
    __forceinline Ref_140F85A70<Instance_140F85A70> MakeRef() { Ref_140F85A70<Instance_140F85A70> r; r.pShared = tInstance.pShared; Instance_140F85A70* const p = r.pShared ? r.pShared : New(); if (p) { r.pShared = p; p->AddRef(); } return r; }
    __forceinline Ref_140F85A70<Instance_140F85A70> MakeRef2() { Instance_140F85A70* p = tInstance.pShared; if (!p) p = New(); return Ref_140F85A70<Instance_140F85A70>(p, 0); }
    __forceinline void MakeRef3(Ref_140F85A70<Instance_140F85A70>& r) { r.pShared = tInstance.pShared; Instance_140F85A70* const p = r.pShared ? r.pShared : New(); if (p) { r.pShared = p; p->AddRef(); } }
    __forceinline void Fill(Instance_140F85A70& t) { t.p28 = a1D8; t.p30 = a218; t.sub_0000000140F84700(tData.p); }
    __forceinline void Fill(Ref_140F85A70<Instance_140F85A70>& t) { t.pShared->p28 = a1D8; t.pShared->p30 = a218; t.pShared->sub_0000000140F84700(tData.p); }
    bool sub_0000000140F85A70();
};

// Loads the animation's data from its file and hands it to the instance, which is made when there is none yet.
// 0x0000000140F85A70
bool Animation_140F85A70::sub_0000000140F85A70()
{
    const Ref_140F86510 tOld(tData);
    tData.Clear();
    String_1407FC910 tFile(tPath);
    if (!tFile.Text()->IsEmpty())
    {
        bool bFlag = false;
        Registry_0000000140F9C180* const pRegistry = pContext->pLoader->GetRegistry();
        if (!pRegistry)
            return false;
        int nAlign = 0x10000;
        sub_0000000140F3B860(pRegistry, (Ref_0000000140F9C180*)&tFile, &bFlag, &nAlign);
        {
            Text_140F85A70 tCopy(tFile);
            CutExtension(tCopy);
            *tFile.Text() = tCopy + ".pkan";
        }
        {
            const Ref_140F85A70<File_140F86510> tLoaded = pContext->pLoader->Load(*tFile.Text(), false, nullptr, nullptr);
            if (tLoaded.pShared)
                tData = tLoaded.pShared->sub_0000000140F86510();
        }
        if (!tData.p && !tNames.IsEmpty())
        {
            const Slice_140F85A70 tName(Move(Slice_140F85A70(((const String_1407FC910&)tNames.Get().sub_00000001407FC910()).Text())));
        }
    }
    {
        Ref_140F85A70<Instance_140F85A70> tNew(tInstance);
        if (!tNew.pShared)
            tNew.Assign(New());
        if (tNew.pShared)
        {
            tNew.pShared->p28 = a1D8;
            tNew.pShared->p30 = a218;
            tNew.pShared->sub_0000000140F84700(tData.p);
        }
        tInstance.Assign(tNew.pShared);
    }
    sub_00000001407EC940((Owner_140F58E60*)this);
    return true;
}
