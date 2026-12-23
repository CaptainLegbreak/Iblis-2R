struct ByteArray_0000000140104860
{
    unsigned char* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};
void sub_0000000140104860(ByteArray_0000000140104860* pArray, unsigned char* pDest);   // 0x0000000140104860

// A byte array with N bytes of inline storage; the top bit of the capacity marks the inline buffer.
template <unsigned long long N>
struct InlineBytes_1400F9530
{
    unsigned char* pData;
    unsigned long long nCount;
    unsigned long long nCapacity : 63;
    unsigned long long bInline : 1;
    unsigned char aInline[N];

    // Empties the array and moves heap storage back to the inline buffer.
    void Reset()
    {
        nCount = 0;
        if (nCapacity > 0 && !bInline)
        {
            sub_0000000140104860((ByteArray_0000000140104860*)this, aInline);
            pData = aInline;
            nCapacity = N;
            bInline = 1;
        }
    }
};

extern InlineBytes_1400F9530<0x4000> g_00000001419D6560;   // 0x00000001419D6560
// iblis: differs the global is a byte array with a 0x4000-byte inline buffer
extern InlineBytes_1400F9530<0xC000> g_00000001419DA580;   // 0x00000001419DA580
// iblis: differs the global is a byte array with a 0xC000-byte inline buffer

// Empties both scratch byte arrays.
// 0x00000001400F9530
void sub_00000001400F9530()
{
    g_00000001419D6560.Reset();
    g_00000001419DA580.Reset();
}
