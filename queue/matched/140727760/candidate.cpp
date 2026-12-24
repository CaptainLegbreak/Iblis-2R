// Constructs a buffer that starts on its own 0xC00 bytes of inline storage, with room for 0x40 entries.
struct InlineBuffer_140727760
{
    char aInline[0xC00];     // 0x000
    void* pData;             // 0xC00
    unsigned long long nCapacity;   // 0xC08
    InlineBuffer_140727760();
};

// 0x0000000140727760
InlineBuffer_140727760::InlineBuffer_140727760()
    : pData(this), nCapacity(0x40)
{
}
