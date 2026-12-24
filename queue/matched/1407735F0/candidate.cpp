typedef void (*Free_00000001405A5060)(void*,int);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void** ppBlock);   // 0x0000000140771F10

struct Entry_1407735F0 { void* key; void* pData; void* extra; };
struct Array_1407735F0 { Entry_1407735F0* pEntries; unsigned int nCount; };

static inline void FreeBlock(void* p)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, 0);
    else
        reinterpret_cast<Free_00000001405A5060>(sub_0000000140771F10)(p, 0);
}

// 0x00000001407735F0
void sub_00000001407735F0(Array_1407735F0* self)
{
    if (self->pEntries)
    {
    unsigned int n = self->nCount;
    Entry_1407735F0* end = self->pEntries + n;
    for (int i = -(int)n; i < 0; ++i)
    {
        if (end[i].pData)
        {
            FreeBlock(end[i].pData);
            end[i].pData = nullptr;
        }
    }
    }
    if (self->pEntries)
    {
        FreeBlock(self->pEntries);
        self->pEntries = nullptr;
    }
}
