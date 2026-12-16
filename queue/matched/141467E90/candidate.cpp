// Botan's xor_buf on a byte vector: XORs length bytes of in into the vector's data, 16 bytes at a time, then the tail.
typedef unsigned char uint8_t;
typedef unsigned long long uint64_t;

struct ByteVector_141467E90
{
    uint8_t* pFirst;
    uint8_t* pLast;
    uint8_t* pEnd;
    uint8_t* data() { return pFirst; }
};

inline void xor_buf(uint8_t out[], const uint8_t in[], unsigned long long length)
{
    while (length >= 16)
    {
        uint64_t x1 = ((const uint64_t*)in)[1] ^ ((uint64_t*)out)[1];
        ((uint64_t*)out)[0] ^= ((const uint64_t*)in)[0];
        ((uint64_t*)out)[1] = x1;
        out += 16; in += 16; length -= 16;
    }
    while (length)
    {
        *out++ ^= *in++;
        --length;
    }
}

// 0x0000000141467E90
void sub_0000000141467E90(ByteVector_141467E90& out, const uint8_t* in, unsigned long long n)
{
    xor_buf(out.data(), in, n);
}
