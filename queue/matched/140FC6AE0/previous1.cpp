typedef void (*Free_0000000140614050)(void*,int);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
void sub_00000001407E3030(void** ppBlock);   // 0x00000001407E3030
void sub_0000000140FC6810(void* pMember);   // 0x0000000140FC6810

struct EntryView_140FC6AE0
{
    void* pData;          // 0x00
    char aPad[0x50];      // 0x08
    char aMember[0x18];   // 0x58
    char aPad2[0x08];     // 0x70
};

struct Array_140FC6AE0
{
    void* pEntries;      // 0x00
    unsigned int nCount; // 0x08
};

static inline void FreeBlock_140FC6AE0(void* p)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(p, 0);
    else
        reinterpret_cast<Free_0000000140614050>(sub_00000001407E3030)(p, 0);
}

// 0x0000000140FC6AE0
void sub_0000000140FC6AE0(Array_140FC6AE0* self)
{
    if (self->pEntries)
    {
        unsigned int n = self->nCount;
        char* end = reinterpret_cast<char*>(self->pEntries) + static_cast<unsigned long long>(n) * 0x78 + 8;
        for (int i = -(int)n; i < 0; ++i)
        {
            char* p = end + i * 0x78;
            sub_0000000140FC6810(p + 0x58);
            void* pData = *reinterpret_cast<void**>(p);
            if (pData)
            {
                FreeBlock_140FC6AE0(pData);
                *reinterpret_cast<void**>(p) = nullptr;
            }
        }
    }
    if (self->pEntries)
    {
        FreeBlock_140FC6AE0(self->pEntries);
        self->pEntries = nullptr;
    }
}
