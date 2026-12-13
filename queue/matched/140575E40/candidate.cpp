// A vector's clear(): destroy each 0xB8-byte element of [begin, end), then end = begin.
struct Buffer_140561100
{
    char _unk0x00[0x18];
};

struct Object_140561100
{
    Buffer_140561100 tFirst;                         // +0x00
    char _unk0x18[0x40];
    Buffer_140561100 tSecond;                        // +0x58
    char _unk0x70[0x42];
    bool bReady;                                     // +0xB2
    char _unk0xB3[0x5];                              // the vector's stride is 0xB8
};

struct sub_0000000140575E40_Vector { char pad[0x38]; Object_140561100* pFirst; Object_140561100* pLast; };

void sub_0000000140561100(Object_140561100* pThis);   // 0x0000000140561100

// 0x0000000140575E40
void sub_0000000140575E40(sub_0000000140575E40_Vector* pVector)
{
    Object_140561100* pLast = pVector->pLast;
    for (Object_140561100* p = pVector->pFirst; p != pLast; ++p)
    {
        sub_0000000140561100(p);
    }
    pVector->pLast = pVector->pFirst;
}
