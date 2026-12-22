// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// blz::string: 24 bytes of header, then a 16-byte inline buffer.
class String
{
public:
    String() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { aBuffer[0] = 0; }
    String(const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
    ~String()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
    void MoveFrom(String& tOther);   // 0x0000000140088E90

    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18
};
struct FormattedText
{
    FormattedText(const char* szFormat, ...);   // 0x0000000140BC1560

    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
};
struct StringView
{
    const char* pData;
    unsigned long long nSize;
};
unsigned long long sub_000000014005F220(const char* pText, unsigned long long nTextSize, const char* pNeedle, unsigned long long nStart, unsigned long long nNeedleSize);   // 0x000000014005F220
long long sub_000000014005EF30(char* pThis);   // 0x000000014005EF30
__declspec(noreturn) void sub_00000001413995E0(const char* pszExpression, const char* pszFile, int nLine);   // 0x00000001413995E0
// iblis: differs the callee ignores its arguments, but the original passes them

// The library's string stream: a stream with a virtual ios base over a buffer that writes into a string.
struct StreamBuffer
{
    StreamBuffer() : pGetStart(nullptr), pGet(nullptr), pGetEnd(nullptr), pPutStart(nullptr), pPut(nullptr), pPutEnd(nullptr) {}
    ~StreamBuffer() {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;

    char* pGetStart;    // 0x08
    char* pGet;         // 0x10
    char* pGetEnd;      // 0x18
    char* pPutStart;    // 0x20
    char* pPut;         // 0x28
    char* pPutEnd;      // 0x30
};
struct StringBuffer : StreamBuffer   // vtable 0x0000000141732118
{
    explicit StringBuffer(int nOpenMode) : nMode(nOpenMode) {}
    ~StringBuffer();   // 0x00000001403265B0
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140326920

    String GetText()
    {
        const unsigned long long nLength = pPut - pPutStart;
        if (nLength > tText.nSize)
        {
            tText.pData[nLength] = 0;
            tText.nSize = nLength;
        }
        return String(tText.pData, tText.nSize);
    }

    String tText;   // 0x38
    int nMode;      // 0x60
};
struct IosBase
{
    IosBase() : pBuffer(nullptr), nState(0) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;

    StreamBuffer* pBuffer;   // 0x08
    int nState;              // 0x10
};
#pragma vtordisp(off)   // the image has no displacement field before the virtual base
struct OutStream : virtual IosBase   // vtable 0x0000000141732110
{
    explicit OutStream(StreamBuffer* p) { pBuffer = p; nState = 0; }
    ~OutStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140326AF0
};
struct StringStream : OutStream   // vtable 0x0000000141792910
{
    StringStream() : OutStream(&tBuffer), tBuffer(0x10) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140C804E0

    StringBuffer tBuffer;   // 0x08
};

class __declspec(novtable) RefCount
{
public:
    RefCount() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual void* GetDeleter() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C

    bool IncrementIfNonZero()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};

// A callable kept in place, or behind a tagged pointer when bit 0 is set.
template <class... A> struct Function
{
    struct Callable
    {
        virtual void Destroy(int nFlags);
        virtual void Invoke(A&&... args);
    };
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nTagged;
    };
    long long aStorage[4];

    __forceinline void operator()(A... args)
    {
        Callable* p = bHeap ? (Callable*)(nTagged & ~1ull) : (Callable*)this;
        p->Invoke(static_cast<A&&>(args)...);
    }
};

struct Value;
struct VarBase
{
    char _pad00[0xB0];
    int nSource;                                                     // 0x0B0, where the value came from; 0: the default
    char _padB4[0x128 - 0xB4];
    Function<StringStream&, bool, bool> fnPrint;      // 0x128
    Function<const Value&> fnSet;                                    // 0x150

    void Set(const Value& tValue)
    {
        const Value* const pValue = &tValue;
        fnSet(*pValue);
    }
};

struct Member20_14057E040;
Member20_14057E040* sub_0000000140097000(Member20_14057E040* pThis, Member20_14057E040* pRight);   // 0x0000000140097000
// iblis: differs folded by the linker with the move constructor of another pair; here it is the move assignment
// A shared reference: the object and its control block.
template <class T> struct SharedRef
{
    T* pObject;            // 0x00
    RefCount* pRefCount;   // 0x08

    SharedRef() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef(T* p, RefCount* c) : pObject(p), pRefCount(c) {}
    SharedRef(const SharedRef& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
    SharedRef(SharedRef&& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        o.pObject = nullptr;
        o.pRefCount = nullptr;
    }
    ~SharedRef()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    // The object goes first; the reference counts follow once it is in place.
    void Swap(SharedRef& o)
    {
        T* p = pObject;
        pObject = o.pObject;
        *(T* volatile*)&o.pObject = p;
        RefCount* c = *(RefCount* volatile*)&o.pRefCount;
        o.pRefCount = pRefCount;
        pRefCount = c;
    }
    SharedRef& MoveFrom(SharedRef&& o) { return *(SharedRef*)sub_0000000140097000((Member20_14057E040*)this, (Member20_14057E040*)&o); }
    __forceinline SharedRef& operator=(SharedRef&& o)
    {
        SharedRef(static_cast<SharedRef&&>(o)).Swap(*this);
        return *this;
    }
    __forceinline SharedRef& operator=(const SharedRef& o)
    {
        SharedRef(o).Swap(*this);
        return *this;
    }
};
typedef SharedRef<VarBase> VarRef;


struct Value
{
    char _pad00[0x28];
};
template <class V> struct Node
{
    Node* pNext;       // 0x00
    String tKey;       // 0x08
    V tValue;          // 0x30
};
template <class V> struct Iterator
{
    Node<V>* pNode;
    void** ppBucket;
    void** ppEnd;
    Iterator() {}
};
struct Override
{
    String tDefault;   // 0x30, the default as text
    Value tValue;      // 0x58
};
template <class V> struct Map
{
    Iterator<V> Find(const StringView& tKey);   // 0x0000000140095180
    V& operator[](const StringView& tKey);      // 0x0000000141324C40

    Node<V>* FindNode(const StringView& tKey)
    {
        Iterator<V> tFound = Find(tKey);
        return tFound.pNode;
    }

    char _pad00[0x20];
};
// The counted copy handed to the array; it is let go one count at a time.
struct PendingRef
{
    VarBase* pObject;
    RefCount* pRefCount;

    explicit PendingRef(const VarRef& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
    ~PendingRef()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount* const p = pRefCount;
            p->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};
struct RefArray
{
    void PushBack(VarRef&& tRef);   // 0x000000014070DF20
    void Add(PendingRef&& tRef) { PushBack(reinterpret_cast<VarRef&&>(tRef)); }

    char _pad00[0x18];
};

VarRef sub_0000000141324230(const StringView& tName, const String& tDescription, const String& tDefault, const int& nFlags);   // 0x0000000141324230

struct Registry
{
    void* pVtbl;                 // 0x00
    Map<Value> tValues;          // 0x08
    Map<Override> tOverrides;    // 0x28
    bool bCheckDuplicates;       // 0x48
    char _pad49[0x1F];
    RefArray tAll;               // 0x68
    Map<VarRef> tVars;           // 0x80

    void Register(const StringView& tName, const String& tDescription, String tDefault, int nFlags, VarRef& tResult);
};

// Registers a text configuration variable, or hands back the one already known by that name; values set before the
// registration are applied to it.
// 0x0000000141323DD0
void Registry::Register(const StringView& tName, const String& tDescription, String tDefault, int nFlags, VarRef& tResult)
{
    Node<VarRef>* const pFound = tVars.FindNode(tName);
    if (pFound)
    {
        if (bCheckDuplicates && sub_000000014005F220(tName.pData, tName.nSize, "Log.Source.", 0, 11) != 0)
        {
            FormattedText tMessage("Duplicate var found: %s", sub_000000014005EF30((char*)&tName));
            sub_00000001413995E0("", "", 0);
        }
        tResult = pFound->tValue;
        return;
    }

    tResult.MoveFrom(sub_0000000141324230(tName, tDescription, tDefault, nFlags));

    Node<Value>* const pSet = tValues.FindNode(tName);
    if (pSet)
        tResult.pObject->Set(pSet->tValue);

    Node<Override>* const pOverride = tOverrides.FindNode(tName);
    if (pOverride)
    {
        StringStream tStream;
        tResult.pObject->fnPrint(tStream, true, false);
        tResult.pObject->Set(pOverride->tValue.tValue);
        String tText = tStream.tBuffer.GetText();
        pOverride->tValue.tDefault.MoveFrom(tText);
    }

    tResult.pObject->nSource = 0;
    tVars[tName] = tResult;
    tAll.Add(PendingRef(tResult));
}
