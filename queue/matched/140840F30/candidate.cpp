// An array with room for N entries of 8 bytes in itself (the capacity's top bit: the storage is the array's own
// buffer, not the heap).
template <unsigned long long N>
struct InlineArray_140840F30
{
    void** pData;                   // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is aBuffer
    void* aBuffer[N];               // 0x18

    InlineArray_140840F30() : pData(aBuffer), nSize(0), nCapacity(0x8000000000000000ull | N) {}
};

struct Lists_140840F30
{
    InlineArray_140840F30<0x100> tArray000;     // 0x000
    InlineArray_140840F30<1> tArray818;         // 0x818
    InlineArray_140840F30<0x20> tArray838;      // 0x838
    InlineArray_140840F30<0x20> tArray950;      // 0x950
    InlineArray_140840F30<1> tArrayA68;         // 0xA68
    InlineArray_140840F30<0x20> tArrayA88;      // 0xA88
    InlineArray_140840F30<0x40> tArrayBA0;      // 0xBA0
    InlineArray_140840F30<1> tArrayDB8;         // 0xDB8
    InlineArray_140840F30<8> tArrayDD8;         // 0xDD8

    Lists_140840F30();
};

// 0x0000000140840F30
Lists_140840F30::Lists_140840F30()
{
}
