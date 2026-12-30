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

// Moves the text: the memory goes along when both use the same allocator.
// 0x0000000140AB6270
String_140B54510::String_140B54510(String_140B54510&& tOther)
{
    Init(tOther.nTag);
    Take(tOther);
}
