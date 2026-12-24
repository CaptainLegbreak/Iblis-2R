// Frees everything an object owns, last member first: two raw buffers, seven arrays of one kind, three other
// arrays, a buffer at +0x38, two more arrays and the buffer at +0x00. Each raw buffer goes to the free hook when one
// is set (else 0x140771F10) and is cleared.

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

struct Array_140ECFE40;
void sub_0000000140ECFE40(Array_140ECFE40* pThis);   // 0x0000000140ECFE40
struct Array_140ECFEE0;
void sub_0000000140ECFEE0(Array_140ECFEE0* pArray);   // 0x0000000140ECFEE0
struct Array_140ECFFB0;
void sub_0000000140ECFFB0(Array_140ECFFB0* pThis);   // 0x0000000140ECFFB0
struct Array_140ED0050;
void sub_0000000140ED0050(Array_140ED0050* pThis);   // 0x0000000140ED0050
struct Array_140ED00F0;
void sub_0000000140ED00F0(Array_140ED00F0* pThis);   // 0x0000000140ED00F0

inline void FreeBuffer_140ECF980(void*& pBuffer)
{
    if (pBuffer)
    {
        if (g_0000000141CF8068)
            g_0000000141CF8068(pBuffer, 0);
        else
            sub_0000000140771F10(pBuffer, 0);
        pBuffer = nullptr;
    }
}

struct Object_140ECF980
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

// 0x0000000140ECF980
void sub_0000000140ECF980(Object_140ECF980* pThis)
{
    FreeBuffer_140ECF980(pThis->pBufferF0);
    FreeBuffer_140ECF980(pThis->pBufferE0);
    sub_0000000140ED00F0(reinterpret_cast<Array_140ED00F0*>(pThis->aArrays70[6]));
    sub_0000000140ED00F0(reinterpret_cast<Array_140ED00F0*>(pThis->aArrays70[5]));
    sub_0000000140ED00F0(reinterpret_cast<Array_140ED00F0*>(pThis->aArrays70[4]));
    sub_0000000140ED00F0(reinterpret_cast<Array_140ED00F0*>(pThis->aArrays70[3]));
    sub_0000000140ED00F0(reinterpret_cast<Array_140ED00F0*>(pThis->aArrays70[2]));
    sub_0000000140ED00F0(reinterpret_cast<Array_140ED00F0*>(pThis->aArrays70[1]));
    sub_0000000140ED00F0(reinterpret_cast<Array_140ED00F0*>(pThis->aArrays70[0]));
    sub_0000000140ED0050(reinterpret_cast<Array_140ED0050*>(pThis->tArray60));
    sub_0000000140ECFFB0(reinterpret_cast<Array_140ECFFB0*>(pThis->tArray50));
    FreeBuffer_140ECF980(pThis->pBuffer38);
    sub_0000000140ECFEE0(reinterpret_cast<Array_140ECFEE0*>(pThis->tArray20));
    sub_0000000140ECFE40(reinterpret_cast<Array_140ECFE40*>(pThis->tArray10));
    FreeBuffer_140ECF980(pThis->pBuffer00);
}
