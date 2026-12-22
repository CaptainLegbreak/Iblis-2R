struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
struct View_140111C30;
String_140035890* sub_0000000140111C30(String_140035890* pString, const View_140111C30* pView);   // 0x0000000140111C30

// A string with a 0x9A-character buffer of its own; a negative capacity means the storage is not owned.
struct String_140069D50
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x9B];                     // 0x18

    String_140069D50(const char* pText);   // 0x0000000140069D50
    String_140069D50(const String_140069D50& tOther) { sub_0000000140111C30((String_140035890*)this, (const View_140111C30*)&tOther); }
    __forceinline ~String_140069D50()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
union Storage_14057C900;
Storage_14057C900* sub_000000014057C900(Storage_14057C900* pThis, const Storage_14057C900* pOther);   // 0x000000014057C900

struct Handler_140703880
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_140703880
{
    unsigned long long nTag;                // 0x00
    char aStorage[0x40];                   // 0x08

    Function_140703880() : nTag(1) {}
    Function_140703880(const Function_140703880& tOther) { sub_000000014057C900((Storage_14057C900*)this, (const Storage_14057C900*)&tOther); }
    __forceinline ~Function_140703880()
    {
        Handler_140703880* p = (*(const unsigned char*)&nTag & 1) ? (Handler_140703880*)(nTag & ~1ULL) : (Handler_140703880*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Object_140066270;
void sub_0000000140066270(Object_140066270* pThis);   // 0x0000000140066270

struct Request_140846540
{
    String_140069D50 tPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_140703880 tDone;               // 0xC0

    Request_140846540(const char* pText, unsigned char n) : tPath(pText), nPriority(n) {}
    Request_140846540(const Request_140846540& tOther) = default;
    ~Request_140846540() {}
};
// non-original: the copy whose destructor stayed a call of its own.
struct Holder_140703880
{
    union { Request_140846540 t; };
    Holder_140703880(const Request_140846540& o) : t(o) {}
    ~Holder_140703880() { sub_0000000140066270((Object_140066270*)&t); }
};
struct Handle_140846540
{
    void* pObject;                          // 0x00
    void* pRefCount;                        // 0x08
    Handle_140846540(const Handle_140846540&);
};
Handle_140846540 sub_0000000140846540(Request_140846540 tRequest, int nMode);   // 0x0000000140846540

struct Loader_140703880
{
    const char* pText;                      // 0x00
};

// Asks for the resource at a path, at priority 100 and with nothing to call when it is done.
// 0x0000000140703880
Handle_140846540 sub_0000000140703880(const Loader_140703880* pPath, int nMode)
{
    Request_140846540 tRequest(pPath->pText, 100);
    return sub_0000000140846540(Holder_140703880(tRequest).t, nMode);
}
