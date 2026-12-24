typedef void (*Free_00000001405A5060)(void*,int);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
void sub_0000000140771F10(void** ppBlock);   // 0x0000000140771F10
struct Array_140E89B70;
void sub_0000000140E89B70(Array_140E89B70* self);   // 0x0000000140E89B70

struct EntryView_140F42600
{
    void* pData;          // 0x00
    char aPad[0x10];      // 0x08
    char aMember[0x18];   // 0x18
    char aPad2[0x08];     // 0x30
};

struct Array_140F42600
{
    void* pEntries;      // 0x00
    unsigned int nCount; // 0x08
};

static inline void FreeBlock_140F42600(void* p)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, 0);
    else
        reinterpret_cast<Free_00000001405A5060>(sub_0000000140771F10)(p, 0);
}

// 0x0000000140F42600
void sub_0000000140F42600(Array_140F42600* self)
{
    if (self->pEntries)
    {
        unsigned int n = self->nCount;
        char* end = reinterpret_cast<char*>(self->pEntries) + static_cast<unsigned long long>(n) * 0x38 + 8;
        for (int i = -(int)n; i < 0; ++i)
        {
            char* p = end + i * 0x38;
            sub_0000000140E89B70((Array_140E89B70*)(p + 0x18));
            void* pData = *reinterpret_cast<void**>(p);
            if (pData)
            {
                FreeBlock_140F42600(pData);
                *reinterpret_cast<void**>(p) = nullptr;
            }
        }
    }
    if (self->pEntries)
    {
        FreeBlock_140F42600(self->pEntries);
        self->pEntries = nullptr;
    }
}
