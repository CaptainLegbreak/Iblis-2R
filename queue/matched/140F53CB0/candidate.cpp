// Frees everything an object owns, last member first: two raw buffers, seven arrays of one kind, three other
// arrays, a buffer at +0x38, two more arrays and the buffer at +0x00. Each raw buffer goes to the free hook when one
// is set (else 0x1407E3030) and is cleared.

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

struct Array_140F54170;
void sub_0000000140F54170(Array_140F54170* pThis);   // 0x0000000140F54170
struct Array_140F54210;
void sub_0000000140F54210(Array_140F54210* pArray);   // 0x0000000140F54210
struct Array_140F542E0;
void sub_0000000140F542E0(Array_140F542E0* pThis);   // 0x0000000140F542E0
struct Array_140F54380;
void sub_0000000140F54380(Array_140F54380* pThis);   // 0x0000000140F54380
struct Array_140F54420;
void sub_0000000140F54420(Array_140F54420* pThis);   // 0x0000000140F54420

inline void FreeBuffer_140F53CB0(void*& pBuffer)
{
    if (pBuffer)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(pBuffer, 0);
        else
            sub_00000001407E3030(pBuffer, 0);
        pBuffer = nullptr;
    }
}

struct Object_140F53CB0
{
    void* pBuffer00;   // 0x00
    unsigned char pad0x08[0x8];
    unsigned char tArray10[0x10];   // 0x10
    unsigned char tArray20[0x18];   // 0x20
    void* pBuffer38;   // 0x38
    unsigned char pad0x40[0x10];
    unsigned char tArray50[0x10];   // 0x50
    unsigned char tArray60[0x10];   // 0x60
    unsigned char aArrays70[7][0x10];   // 0x70
    void* pBufferE0;   // 0xE0
    unsigned char pad0xE8[0x8];
    void* pBufferF0;   // 0xF0
};

// 0x0000000140F53CB0
void sub_0000000140F53CB0(Object_140F53CB0* pThis)
{
    FreeBuffer_140F53CB0(pThis->pBufferF0);
    FreeBuffer_140F53CB0(pThis->pBufferE0);
    sub_0000000140F54420(reinterpret_cast<Array_140F54420*>(pThis->aArrays70[6]));
    sub_0000000140F54420(reinterpret_cast<Array_140F54420*>(pThis->aArrays70[5]));
    sub_0000000140F54420(reinterpret_cast<Array_140F54420*>(pThis->aArrays70[4]));
    sub_0000000140F54420(reinterpret_cast<Array_140F54420*>(pThis->aArrays70[3]));
    sub_0000000140F54420(reinterpret_cast<Array_140F54420*>(pThis->aArrays70[2]));
    sub_0000000140F54420(reinterpret_cast<Array_140F54420*>(pThis->aArrays70[1]));
    sub_0000000140F54420(reinterpret_cast<Array_140F54420*>(pThis->aArrays70[0]));
    sub_0000000140F54380(reinterpret_cast<Array_140F54380*>(pThis->tArray60));
    sub_0000000140F542E0(reinterpret_cast<Array_140F542E0*>(pThis->tArray50));
    FreeBuffer_140F53CB0(pThis->pBuffer38);
    sub_0000000140F54210(reinterpret_cast<Array_140F54210*>(pThis->tArray20));
    sub_0000000140F54170(reinterpret_cast<Array_140F54170*>(pThis->tArray10));
    FreeBuffer_140F53CB0(pThis->pBuffer00);
}
