// iblis: std:c++17
#include <atomic>
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    __forceinline bool Lock()
    {
        std::atomic<long>& a = *reinterpret_cast<std::atomic<long>*>(const_cast<long*>(&nUses));
        long n;
        do
        {
            n = a.load(std::memory_order_relaxed);
            if (n == 0)
                return false;
        } while (!a.compare_exchange_strong(n, n + 1));
        return true;
    }
    void AddWeak() { _InterlockedExchangeAdd(&nWeaks, 1); }
    void ReleaseWeak()
    {
        const long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nLeft - 1 == 0)
            DeleteThis();
    }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            ReleaseWeak();
        }
    }
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct StreamBufIterator_141342E60
{
    void* pBuf;                             // 0x00
};
struct String_140035890;
String_140035890* sub_0000000141342E60(String_140035890* pString, StreamBufIterator_141342E60* pFirst, StreamBufIterator_141342E60* pLast);   // 0x0000000141342E60
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_140035890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    String_140035890(const String_140035890& t) { sub_000000014005CDA0(this, t.pData, t.nSize); }
    String_140035890(StreamBufIterator_141342E60 tFirst, StreamBufIterator_141342E60 tLast) { sub_0000000141342E60(this, &tFirst, &tLast); }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Target_141342840
{
    virtual void Destroy(int nFlags);
    virtual void Call();
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_141342840
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long aWords[5];       // 0x00
    };

    Target_141342840* Get() const
    {
        return bHeap ? reinterpret_cast<Target_141342840*>(aWords[0] & ~1ull) : reinterpret_cast<Target_141342840*>(const_cast<Callback_141342840*>(this));
    }
    void Reset()
    {
        if (Target_141342840* p = Get())
        {
            p->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    ~Callback_141342840() { Reset(); }
};
void sub_0000000141142F20(void* pObject);   // 0x0000000141142F20
struct StreamBase_141342840
{
    StreamBase_141342840() : pBuffer(nullptr), nState(0) {}
    virtual void* DeletingDestructor(unsigned int nFlags);   // 0x0000000140322CB0

    void* pBuffer;                          // 0x08
    int nState;                             // 0x10
};
#pragma vtordisp(off)   // the image has no displacement field before the virtual base
struct InStream_141342840 : virtual StreamBase_141342840   // vtable 0x0000000141732030
{
    InStream_141342840() : nRead(0) {}
    ~InStream_141342840() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140326B60

    unsigned long long nRead;               // 0x08
};
struct FileBuffer_141342840
{
    void* a[14];                            // 0x00

    ~FileBuffer_141342840() { sub_0000000141142F20(this); }
};
struct FileInStream_141342840 : InStream_141342840   // vtable 0x00000001417F97F8
{
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000141342DD0

    FileBuffer_141342840 tBuffer;          // 0x10
};
// The stream as a local. The constructor is a wrapper's, because the link dropped the hidden "most derived"
// argument of the stream's own.
struct FileStream_141342840
{
    FileInStream_141342840 tStream;

    FileStream_141342840(const String_140035890& tPath);   // 0x0000000141342CF0
    void* GetBuffer() const { return tStream.pBuffer; }
};
struct View_141342840
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    View_141342840(const String_140035890& t) : pData(t.pData), nSize(t.nSize) {}
};
struct Listener_141342840
{
    virtual void Slot0();
    virtual void OnError(const String_140035890& tText);
    virtual bool OnData(const View_141342840& tData);
    virtual void OnDone();
};
// A counted pointer that doesn't keep its object alive.
struct Weak_141342840
{
    Listener_141342840* pObject;                           // 0x00
    RefCount_0000000140847080* pRep;        // 0x08

    Weak_141342840() : pObject(nullptr), pRep(nullptr) {}
    Weak_141342840(const Weak_141342840& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep)
            pRep->AddWeak();
    }
    ~Weak_141342840()
    {
        if (pRep)
            pRep->ReleaseWeak();
    }
};
struct Shared_141342840
{
    Listener_141342840* pObject;                           // 0x00
    RefCount_0000000140847080* pRep;        // 0x08

    Shared_141342840(const Weak_141342840& t) : pObject(nullptr), pRep(t.pRep)
    {
        if (pRep)
        {
            if (pRep->Lock())
                pObject = t.pObject;
            else
                pRep = nullptr;
        }
    }
    ~Shared_141342840()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Reader_141342840
{
    char unk0x00[8];
    Weak_141342840 tListener;              // 0x08
    Callback_141342840 tDone;              // 0x18
};
struct Closure_141342840
{
    Reader_141342840* pReader;             // 0x00
    String_140035890 tPath;                 // 0x08
};

// Reads the whole file and hands its bytes to the listener.
// 0x0000000141342840
void sub_0000000141342840(Closure_141342840* pClosure)
{
    FileStream_141342840 tFile(pClosure->tPath);
    String_140035890 tData(StreamBufIterator_141342E60{tFile.GetBuffer()}, StreamBufIterator_141342E60{nullptr});
    Shared_141342840 tListener(pClosure->pReader->tListener);
    if (tListener.pObject)
    {
        if (!tListener.pObject->OnData(View_141342840(tData)))
            tListener.pObject->OnError(String_140035890("Unable to read file", 19));
        tListener.pObject->OnDone();
        pClosure->pReader->tDone.Get()->Call();
    }
}
