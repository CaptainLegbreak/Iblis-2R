typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Array_140FC6AE0;
void sub_0000000140FC6AE0(Array_140FC6AE0* self);   // 0x0000000140FC6AE0
struct Array_140FC6810;
void sub_0000000140FC6810(Array_140FC6810* self);   // 0x0000000140FC6810
struct Array_140FC68D0;
void sub_0000000140FC68D0(Array_140FC68D0* self);   // 0x0000000140FC68D0
struct Array_140F0DEA0;
void sub_0000000140F0DEA0(Array_140F0DEA0* self);   // 0x0000000140F0DEA0

// A buffer's inline destructor: frees the storage through the free hook and clears the pointer.
struct Buffer_140FC5720
{
    void* pData;
    ~Buffer_140FC5720()
    {
        if (pData)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pData, 0);
            else
                sub_00000001407E3030(pData, 0);
            pData = nullptr;
        }
    }
};

struct Object_140FC5720
{
    char aPad00[0x8];
    Buffer_140FC5720 tBuffer08;   // 0x08
    char aPad10[0x10];
    char aMember20[0x18];         // 0x20
    char aMember38[0x18];         // 0x38
    Buffer_140FC5720 tBuffer50;   // 0x50
    char aPad58[0x50];
    char aMemberA8[0x18];         // 0xA8
    char aMemberC0[0x18];         // 0xC0
};

// Destructor: destroys the members in reverse order, freeing the two buffers.
// 0x0000000140FC5720
void sub_0000000140FC5720(Object_140FC5720* pThis)
{
    sub_0000000140FC6AE0((Array_140FC6AE0*)pThis->aMemberC0);
    sub_0000000140FC6810((Array_140FC6810*)pThis->aMemberA8);
    pThis->tBuffer50.~Buffer_140FC5720();
    sub_0000000140FC68D0((Array_140FC68D0*)pThis->aMember38);
    sub_0000000140F0DEA0((Array_140F0DEA0*)pThis->aMember20);
    pThis->tBuffer08.~Buffer_140FC5720();
}
