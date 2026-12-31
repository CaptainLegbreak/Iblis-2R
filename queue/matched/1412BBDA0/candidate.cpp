// iblis: std:c++17
#include <atomic>
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

class RefCount_00000001407D5F40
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct StreamBufIterator_1412BC3C0
{
    void* pBuf;                             // 0x00
};
struct String_1400357E0;
String_1400357E0* sub_00000001412BC3C0(String_1400357E0* pString, StreamBufIterator_1412BC3C0* pFirst, StreamBufIterator_1412BC3C0* pLast);   // 0x00000001412BC3C0
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    String_1400357E0(StreamBufIterator_1412BC3C0 tFirst, StreamBufIterator_1412BC3C0 tLast) { sub_00000001412BC3C0(this, &tFirst, &tLast); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Target_1412BBDA0
{
    virtual void Destroy(int nFlags);
    virtual void Call();
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1412BBDA0
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long aWords[5];       // 0x00
    };

    Target_1412BBDA0* Get() const
    {
        return bHeap ? reinterpret_cast<Target_1412BBDA0*>(aWords[0] & ~1ull) : reinterpret_cast<Target_1412BBDA0*>(const_cast<Callback_1412BBDA0*>(this));
    }
    void Reset()
    {
        if (Target_1412BBDA0* p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    ~Callback_1412BBDA0() { Reset(); }
};
void sub_00000001410BE8E0(void* pObject);   // 0x00000001410BE8E0
struct StreamBase_1412BBDA0
{
    StreamBase_1412BBDA0() : pBuffer(nullptr), nState(0) {}
    virtual void* DeletingDestructor(unsigned int nFlags);   // 0x00000001402D97C0

    void* pBuffer;                          // 0x08
    int nState;                             // 0x10
};
#pragma vtordisp(off)   // the image has no displacement field before the virtual base
struct InStream_1412BBDA0 : virtual StreamBase_1412BBDA0   // vtable 0x00000001416459C8
{
    InStream_1412BBDA0() : nRead(0) {}
    ~InStream_1412BBDA0() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001402DD670

    unsigned long long nRead;               // 0x08
};
struct FileBuffer_1412BBDA0
{
    void* a[14];                            // 0x00

    ~FileBuffer_1412BBDA0() { sub_00000001410BE8E0(this); }
};
struct FileInStream_1412BBDA0 : InStream_1412BBDA0   // vtable 0x000000014170C2D0
{
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001412BC330

    FileBuffer_1412BBDA0 tBuffer;          // 0x10
};
struct FileInStream_1412BBDA0;
// The library's file stream constructor: the path, the open mode, the sharing mode, and the flag the compiler adds that
// says the virtual base is built here. The link found that it reads none of the last three.
FileInStream_1412BBDA0* sub_00000001412BC250(FileInStream_1412BBDA0* pStream, const String_1400357E0* pPath, int nMode, int nShare, int bWhole);   // 0x00000001412BC250
struct FileStream_1412BBDA0
{
    union { FileInStream_1412BBDA0 tStream; };

    FileStream_1412BBDA0(const String_1400357E0& tPath) { sub_00000001412BC250(&tStream, &tPath, 1, 0x40, 1); }
    ~FileStream_1412BBDA0() { tStream.~FileInStream_1412BBDA0(); }
    void* GetBuffer() const { return tStream.pBuffer; }
};
struct View_1412BBDA0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    View_1412BBDA0(const String_1400357E0& t) : pData(t.pData), nSize(t.nSize) {}
};
struct Listener_1412BBDA0
{
    virtual void Slot0();
    virtual void OnError(const String_1400357E0& tText);
    virtual bool OnData(const View_1412BBDA0& tData);
    virtual void OnDone();
};
// A counted pointer that doesn't keep its object alive.
struct Weak_1412BBDA0
{
    Listener_1412BBDA0* pObject;                           // 0x00
    RefCount_00000001407D5F40* pRep;        // 0x08

    Weak_1412BBDA0() : pObject(nullptr), pRep(nullptr) {}
    Weak_1412BBDA0(const Weak_1412BBDA0& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep)
            pRep->AddWeak();
    }
    ~Weak_1412BBDA0()
    {
        if (pRep)
            pRep->ReleaseWeak();
    }
};
struct Shared_1412BBDA0
{
    Listener_1412BBDA0* pObject;                           // 0x00
    RefCount_00000001407D5F40* pRep;        // 0x08

    Shared_1412BBDA0(const Weak_1412BBDA0& t) : pObject(nullptr), pRep(t.pRep)
    {
        if (pRep)
        {
            if (pRep->Lock())
                pObject = t.pObject;
            else
                pRep = nullptr;
        }
    }
    ~Shared_1412BBDA0()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Reader_1412BBDA0
{
    char unk0x00[8];
    Weak_1412BBDA0 tListener;              // 0x08
    Callback_1412BBDA0 tDone;              // 0x18
};
struct Closure_1412BBDA0
{
    Reader_1412BBDA0* pReader;             // 0x00
    String_1400357E0 tPath;                 // 0x08
};

// Reads the whole file and hands its bytes to the listener.
// 0x00000001412BBDA0
void sub_00000001412BBDA0(Closure_1412BBDA0* pClosure)
{
    FileStream_1412BBDA0 tFile(pClosure->tPath);
    String_1400357E0 tData(StreamBufIterator_1412BC3C0{tFile.GetBuffer()}, StreamBufIterator_1412BC3C0{nullptr});
    Shared_1412BBDA0 tListener(pClosure->pReader->tListener);
    if (tListener.pObject)
    {
        if (!tListener.pObject->OnData(View_1412BBDA0(tData)))
            tListener.pObject->OnError(String_1400357E0("Unable to read file", 19));
        tListener.pObject->OnDone();
        pClosure->pReader->tDone.Get()->Call();
    }
}
