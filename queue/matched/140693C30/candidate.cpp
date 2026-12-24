struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
struct View_1400F2880;
String_1400357E0* sub_00000001400F2880(String_1400357E0* pString, const View_1400F2880* pView);   // 0x00000001400F2880

// A string with a 0x9A-character buffer of its own; a negative capacity means the storage is not owned.
struct String_140064800
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x9B];                     // 0x18

    String_140064800(const char* pText);   // 0x0000000140064800
    String_140064800(const String_140064800& tOther) { sub_00000001400F2880((String_1400357E0*)this, (const View_1400F2880*)&tOther); }
    __forceinline ~String_140064800()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
union Storage_14050DEF0;
Storage_14050DEF0* sub_000000014050DEF0(Storage_14050DEF0* pThis, const Storage_14050DEF0* pOther);   // 0x000000014050DEF0

struct Handler_140693C30
{
    virtual void Destroy(int nFlags);
};

// A callable kept inline or, with the tag bit set, on the heap; tag 1 alone is no callable.
struct Function_140693C30
{
    unsigned long long nTag;                // 0x00
    char aStorage[0x40];                   // 0x08

    Function_140693C30() : nTag(1) {}
    Function_140693C30(const Function_140693C30& tOther) { sub_000000014050DEF0((Storage_14050DEF0*)this, (const Storage_14050DEF0*)&tOther); }
    __forceinline ~Function_140693C30()
    {
        Handler_140693C30* p = (*(const unsigned char*)&nTag & 1) ? (Handler_140693C30*)(nTag & ~1ULL) : (Handler_140693C30*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Object_140061370;
void sub_0000000140061370(Object_140061370* pThis);   // 0x0000000140061370

struct Request_1407D53D0
{
    String_140064800 tPath;                 // 0x00
    unsigned char nPriority;                // 0xB8
    Function_140693C30 tDone;               // 0xC0

    Request_1407D53D0(const char* pText, unsigned char n) : tPath(pText), nPriority(n) {}
    Request_1407D53D0(const Request_1407D53D0& tOther) = default;
    ~Request_1407D53D0() {}
};
// non-original: the copy whose destructor stayed a call of its own.
struct Holder_140693C30
{
    union { Request_1407D53D0 t; };
    Holder_140693C30(const Request_1407D53D0& o) : t(o) {}
    ~Holder_140693C30() { sub_0000000140061370((Object_140061370*)&t); }
};
struct Handle_1407D53D0
{
    void* pObject;                          // 0x00
    void* pRefCount;                        // 0x08
    Handle_1407D53D0(const Handle_1407D53D0&);
};
Handle_1407D53D0 sub_00000001407D53D0(Request_1407D53D0 tRequest, int nMode);   // 0x00000001407D53D0

struct Loader_140693C30
{
    const char* pText;                      // 0x00
};

// Asks for the resource at a path, at priority 100 and with nothing to call when it is done.
// 0x0000000140693C30
Handle_1407D53D0 sub_0000000140693C30(const Loader_140693C30* pPath, int nMode)
{
    Request_1407D53D0 tRequest(pPath->pText, 100);
    return sub_00000001407D53D0(Holder_140693C30(tRequest).t, nMode);
}
