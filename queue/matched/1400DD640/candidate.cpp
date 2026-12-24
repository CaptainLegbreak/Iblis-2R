struct ByteArray_00000001400E81B0
{
    unsigned char* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};
void sub_00000001400E81B0(ByteArray_00000001400E81B0* pArray, unsigned char* pDest);   // 0x00000001400E81B0

// A byte array with N bytes of inline storage; the top bit of the capacity marks the inline buffer.
template <unsigned long long N>
struct InlineBytes_1400DD640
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
            sub_00000001400E81B0((ByteArray_00000001400E81B0*)this, aInline);
            pData = aInline;
            nCapacity = N;
            bInline = 1;
        }
    }
};

extern InlineBytes_1400DD640<0x4000> g_00000001418E7530;   // 0x00000001418E7530
extern InlineBytes_1400DD640<0xC000> g_00000001418EB550;   // 0x00000001418EB550

// Empties both scratch byte arrays.
// 0x00000001400DD640
void sub_00000001400DD640()
{
    g_00000001418E7530.Reset();
    g_00000001418EB550.Reset();
}
