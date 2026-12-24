typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Array_140F42810;
void sub_0000000140F42810(Array_140F42810* self);   // 0x0000000140F42810
struct Array_140F42540;
void sub_0000000140F42540(Array_140F42540* self);   // 0x0000000140F42540
struct Array_140F42600;
void sub_0000000140F42600(Array_140F42600* self);   // 0x0000000140F42600
struct Array_140E89B70;
void sub_0000000140E89B70(Array_140E89B70* self);   // 0x0000000140E89B70

// A buffer's inline destructor: frees the storage through the free hook and clears the pointer.
struct Buffer_140F41450
{
    void* pData;
    ~Buffer_140F41450()
    {
        if (pData)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pData, 0);
            else
                sub_0000000140771F10(pData, 0);
            pData = nullptr;
        }
    }
};

struct Object_140F41450
{
    char aPad00[0x8];
    Buffer_140F41450 tBuffer08;   // 0x08
    char aPad10[0x10];
    char aMember20[0x18];         // 0x20
    char aMember38[0x18];         // 0x38
    Buffer_140F41450 tBuffer50;   // 0x50
    char aPad58[0x50];
    char aMemberA8[0x18];         // 0xA8
    char aMemberC0[0x18];         // 0xC0
};

// Destructor: destroys the members in reverse order, freeing the two buffers.
// 0x0000000140F41450
void sub_0000000140F41450(Object_140F41450* pThis)
{
    sub_0000000140F42810((Array_140F42810*)pThis->aMemberC0);
    sub_0000000140F42540((Array_140F42540*)pThis->aMemberA8);
    pThis->tBuffer50.~Buffer_140F41450();
    sub_0000000140F42600((Array_140F42600*)pThis->aMember38);
    sub_0000000140E89B70((Array_140E89B70*)pThis->aMember20);
    pThis->tBuffer08.~Buffer_140F41450();
}
