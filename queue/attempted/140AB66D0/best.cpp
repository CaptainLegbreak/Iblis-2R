// The characters in the object, or the address of them and their number.
union Text_140AB6270
{
    char aText[24];                         // the last one holds how many of the 23 characters are free
    struct { const char* pText; unsigned int nLength; unsigned int nRoom; unsigned long long n10; } tHeap;
};
// A text of the network library: up to 23 characters in the object, else in memory of its allocator.
struct String_140B54510
{
    unsigned long long nTag;   // 0x00: the allocator; bit 0: the text is in the object
    Text_140AB6270 t;                       // 0x08

    String_140B54510(String_140B54510&& tOther);
    // Starts out empty, with this allocator.
    void Init(unsigned long long nAllocator)
    {
        Clear();
        nTag = nAllocator | 1;
    }
    void Assign(const char* szText, unsigned int nLength);   // 0x0000000140B54510

    bool IsInline() const { return (*(const unsigned char*)&nTag & 1) != 0; }
    const char* Data() const { return IsInline() ? t.aText : t.tHeap.pText; }
    unsigned int Size() const { return IsInline() ? 23 - (unsigned char)t.aText[23] : t.tHeap.nLength; }
    void Clear()
    {
        t.aText[0] = 0;
        t.aText[23] = 23;
    }
    inline void Take(String_140B54510& o)
    {
        if (&o != this)
        {
            if ((nTag ^ o.nTag) & ~1ull)
                Assign(o.Data(), o.Size());
            else
            {
                nTag = o.nTag;
                t = o.t;
                o.nTag |= 1;
                o.Clear();
            }
        }
    }
};

#include <new>
String_140B54510* sub_0000000140AB6270(String_140B54510* pTo, String_140B54510* pFrom);   // 0x0000000140AB6270
// iblis: differs the constructor of this unit, called as a function

// 0x0000000140AB6270
inline String_140B54510::String_140B54510(String_140B54510&& tOther)
{
    Init(tOther.nTag);
    Take(tOther);
}
inline String_140B54510* Construct(String_140B54510* p, String_140B54510* q) { return new (p) String_140B54510(static_cast<String_140B54510&&>(*q)); }
// Moves nCount texts to memory that holds none yet.
// 0x0000000140AB66D0
String_140B54510* sub_0000000140AB66D0(String_140B54510* pTo, String_140B54510* pFrom, unsigned int nCount)
{
    unsigned long long n = nCount;
    if (n == 0)
        return pTo;
    String_140B54510* p = pTo;
    String_140B54510* const pEnd = p + n;
    String_140B54510* q = pFrom;
    String_140B54510* const pResult = Construct(p++, q++);
    for (; p < pEnd; ++p, ++q)
        Construct(p, q);
    return pResult;
}
