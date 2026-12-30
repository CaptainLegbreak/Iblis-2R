#include <new>

// A value that may be missing, kept as bytes with a flag behind it.
template <class T> struct Optional
{
    alignas(T) unsigned char aValue[sizeof(T)];
    bool bSet;
    Optional() : bSet(false) {}
    ~Optional()
    {
        if (bSet)
            ((T*)aValue)->~T();
    }
    explicit operator bool() const { return bSet; }
    bool has_value() const { return bSet; }
    const T& operator*() const { return *(const T*)aValue; }
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

// The message string: data pointer, size, capacity and a 16-byte inline buffer.
struct ProtoString_14132B2C0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[0x10];
    ProtoString_14132B2C0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        aInline[0] = 0;
    }
};
// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

inline void* operator new(unsigned long long nSize, IAllocator* pAllocator, unsigned long long nAlignment) noexcept { return pAllocator->Allocate(nSize, nAlignment); }

// A text with room for 64 characters in the object.
struct Text_140C1A2C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10: negative while the text is in the object
    char aInline[0x40];                     // 0x18

    ~Text_140C1A2C0()
    {
        if (nCapacity >= 0)
        {
            char* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Overrides_140B89610
{
    Optional<int> tFirst;                      // 0x00
    Optional<unsigned long long> tSecond;      // 0x08
    Optional<int> tFourth;                     // 0x18
    Optional<Text_140C1A2C0> tThird;           // 0x20
};
void sub_0000000140B89610(Overrides_140B89610* pOut);   // 0x0000000140B89610

// assigns from text and length
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// The generated protobuf message with the header of an event.
struct Message_140C1A2C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();                   // 0x18

    void* _unknown_fields_;                 // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    void* p0018;                            // 0x18
    int nFirst;                             // 0x20
    int n0024;                              // 0x24
    void* p0028;                            // 0x28
    ProtoString_14132B2C0* pPlatform;       // 0x30
    unsigned long long nSecond;             // 0x38

    void set_first(int n) { _has_bits_[0] |= 0x1; nFirst = n; }
    void set_second(unsigned long long n) { _has_bits_[0] |= 0x20; nSecond = n; }
    void set_platform(const char* szValue, unsigned long long nLength)
    {
        _has_bits_[0] |= 0x10;
        if (pPlatform == g_0000000141CFBD30)
            pPlatform = new (GetAllocator(), 0x10) ProtoString_14132B2C0();
        ((String_1400357E0*)pPlatform)->assign(szValue, nLength);
    }
};

// Fills in the header of an event: the account values that are known, and the platform.
// 0x0000000140C1A2C0
void sub_0000000140C1A2C0(Message_140C1A2C0* pMessage)
{
    pMessage->Clear();
    Overrides_140B89610 tKnown;
    sub_0000000140B89610(&tKnown);
    if (tKnown.tFirst)
        pMessage->set_first(*tKnown.tFirst);
    if (tKnown.tSecond)
        pMessage->set_second(*tKnown.tSecond);
    pMessage->set_platform("Windows", 7);
}
