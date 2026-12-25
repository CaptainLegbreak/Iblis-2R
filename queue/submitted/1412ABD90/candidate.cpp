// iblis: std:c++17
#include <new>
#include <atomic>
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// blz::string: 24 bytes of header, then a 16-byte inline buffer.
class String
{
public:
    String() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { pData[0] = 0; }
    __forceinline String(const char* pText, unsigned long long nLength) { sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    String(const String& tOther);
    void MoveFrom(String& tOther);   // 0x000000014007A040
    ~String()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }

    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18
};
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
struct StringBuffer : StreamBuffer   // vtable 0x0000000141645A68
{
    explicit StringBuffer(int nOpenMode) : nMode(nOpenMode) {}
    ~StringBuffer();   // 0x00000001402DD0C0
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001402DD430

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
    ~IosBase() {}
    virtual void* DeletingDestructor(unsigned int nFlags);   // 0x00000001402D97C0

    void Init(StreamBuffer* p) { pBuffer = p; nState = p == nullptr; }

    StreamBuffer* pBuffer;   // 0x08
    int nState;              // 0x10
};
#pragma vtordisp(off)   // the image has no displacement field before the virtual base
struct OutStream : virtual IosBase   // vtable 0x0000000141645B18
{
    explicit OutStream(StreamBuffer* p) { Init(p); }
    ~OutStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001402DD600
};
extern const char g_00000001416A5050[];   // 0x00000001416A5050
struct __declspec(novtable) StringStream : OutStream   // vtable 0x00000001416A5050
{
    // The stream's own vtable, which __declspec(novtable) leaves out here: the original stores it in the constructor only.
    __forceinline StringStream() : OutStream(&tBuffer), tBuffer(SetVtable()) {}
    __forceinline int SetVtable()
    {
        *(const void**)static_cast<IosBase*>(this) = g_00000001416A5050;
        return 0x10;
    }
    ~StringStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140C04BB0

    StringBuffer tBuffer;   // 0x08
};
// Room for a stream that is built and ended by hand.
struct StreamRoom
{
    alignas(16) char aRoom[sizeof(StringStream)];

    __forceinline StringStream* Open() { return new (aRoom) StringStream(); }
};
extern "C" unsigned long long strlen(const char* pText);
#pragma intrinsic(strlen)
unsigned long long sub_000000014005F960(const void* pKey, unsigned long long nKeyLength);   // 0x000000014005F960
struct Node_140C2E2D0;
struct String_140C2E2D0;
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60

inline unsigned long long LengthOf(const char* szText) { return *szText ? strlen(szText) : 0; }
struct Node_1412ABD90
{
    Node_1412ABD90* pNext;                            // 0x00
    String tName;                           // 0x08
    String tValue;                          // 0x30
};
// A chained hash table with texts as keys.
struct Map
{
    unsigned long long nBuckets;            // 0x00
    Node_1412ABD90** ppBuckets;                       // 0x08

    Node_1412ABD90* Find(const String& tKey) const
    {
        Node_1412ABD90** const ppFirst = ppBuckets;
        if (!ppFirst)
            return nullptr;
        const unsigned long long nHash = sub_000000014005F960(tKey.pData, tKey.nSize);
        // The function never reads its first argument; what the original passes there is not known, so a 0.
        return *(Node_1412ABD90**)sub_0000000140064A60(0, (Node_140C2E2D0**)&ppFirst[(nBuckets - 1) & nHash], (const String_140C2E2D0*)&tKey);
    }
};
// A name to look up. Its text stays where it is, which the link knew of the functions that look at it, so the pointer is read once.
struct LookupKey
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set: inline storage
    char aBuffer[16];                       // 0x18

    __forceinline LookupKey(const char* pText, unsigned long long nLength) { sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline void Free(char* pOld)
    {
        if (!(nCapacity & 0x8000000000000000ull))
            sub_0000000140B3AC60()->Free(pOld);
    }
};
struct Mutex
{
    virtual void Slot0();
    virtual void Lock(int n);
    virtual void Unlock();
};
struct ScopedLock
{
    Mutex* pMutex;

    ScopedLock(Mutex* p) : pMutex(p) { pMutex->Lock(0); }
    ~ScopedLock() { pMutex->Unlock(); }
};
struct Source
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual bool Write(const String& tName, OutStream& tStream, int n);
};
struct Values
{
    char pad00[0x20];
    Mutex* pMutex;                          // 0x20
    Source* pSource;                        // 0x28
    char pad30[0x38];
    Map tValues;                            // 0x68
    char pad78[0x10];
    String tLast;                           // 0x88

    const char* sub_00000001412ABD90(const char* szName);
};

// The value of a name, from the source if it knows it and from the own list otherwise; null when there is none.
// 0x00000001412ABD90
const char* Values::sub_00000001412ABD90(const char* szName)
{
    StreamRoom tRoom;
    ScopedLock tLock(pMutex);
    const char* szValue = nullptr;
    if (szName)
    {
        StringStream& tStream = *tRoom.Open();
        if (pSource->Write(String(szName, LengthOf(szName)), tStream, 0))
        {
            {
                String tText = tStream.tBuffer.GetText();
                tLast.MoveFrom(tText);
            }
            szValue = tLast.pData;
        }
        else
        {
            LookupKey tKey(szName, LengthOf(szName));
            char* const pText = tKey.pData;
            const Node_1412ABD90* const pNode = tValues.Find((const String&)tKey);
            tKey.Free(pText);
            if (pNode)
                szValue = pNode->tValue.pData;
        }
        tStream.~StringStream();
    }
    return szValue;
}
