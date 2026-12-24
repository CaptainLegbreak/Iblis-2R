extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void*,int);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void** ppBlock);   // 0x0000000140771F10

static inline void FreeBlock(void* p)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, 0);
    else
        reinterpret_cast<Free_00000001405A5060>(sub_0000000140771F10)(p, 0);
}

struct RefCounted_140F32860
{
    virtual ~RefCounted_140F32860();

    long volatile nRefs;                    // 0x08
};

// Text with a small buffer of its own: a negative capacity means the text lives elsewhere.
struct Text_140F32860
{
    char unk0x00[0x10];
    int nCapacity;                          // 0x10
    char unk0x14[0x20 - 0x14];
    union
    {
        char aBuffer[8];
        const char* pText;
    };                                      // 0x20

    const char* CStr() const
    {
        return nCapacity >= 0 ? aBuffer : pText;
    }
};

static inline bool HasText_140F32860(const Text_140F32860* pText)
{
    if (!pText)
        return false;
    const char* sz = pText->CStr();
    return sz && *sz;
}

struct Object_140F32860
{
    char unk0x00[0x50];
    Text_140F32860* pFirst;                 // 0x50
    Text_140F32860* pSecond;                // 0x58
    char unk0x60;                           // 0x60
    bool bReady;                            // 0x61
    char unk0x62[0x68 - 0x62];
    RefCounted_140F32860* pPending;         // 0x68

    bool Update();
};

// Drops the pending object; true when ready or when both texts are set.
// 0x0000000140F32860
bool Object_140F32860::Update()
{
    RefCounted_140F32860* pObject = pPending;
    if (pObject)
    {
        pPending = nullptr;
        if (_InterlockedExchangeAdd(&pObject->nRefs, -1) == 1)
        {
            pObject->~RefCounted_140F32860();
            FreeBlock(pObject);
        }
    }
    return bReady || (HasText_140F32860(pFirst) && HasText_140F32860(pSecond));
}
