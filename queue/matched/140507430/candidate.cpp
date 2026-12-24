// A vector's clear(): destroy each 0xB8-byte element of [begin, end), then end = begin.
struct Buffer_1404F2680
{
    char _unk0x00[0x18];
};

struct Object_1404F2680
{
    Buffer_1404F2680 tFirst;                         // +0x00
    char _unk0x18[0x40];
    Buffer_1404F2680 tSecond;                        // +0x58
    char _unk0x70[0x42];
    bool bReady;                                     // +0xB2
    char _unk0xB3[0x5];                              // the vector's stride is 0xB8
};

struct sub_0000000140507430_Vector { char pad[0x38]; Object_1404F2680* pFirst; Object_1404F2680* pLast; };

void sub_00000001404F2680(Object_1404F2680* pThis);   // 0x00000001404F2680

// 0x0000000140507430
void sub_0000000140507430(sub_0000000140507430_Vector* pVector)
{
    Object_1404F2680* pLast = pVector->pLast;
    for (Object_1404F2680* p = pVector->pFirst; p != pLast; ++p)
    {
        sub_00000001404F2680(p);
    }
    pVector->pLast = pVector->pFirst;
}
