extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void*,int);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void** ppBlock);   // 0x00000001407E3030

static inline void FreeBlock(void* p)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(p, 0);
    else
        reinterpret_cast<Free_0000000140614050>(sub_00000001407E3030)(p, 0);
}

struct RefCounted_140FB6B90
{
    virtual ~RefCounted_140FB6B90();

    long volatile nRefs;                    // 0x08
};

// Text with a small buffer of its own: a negative capacity means the text lives elsewhere.
struct Text_140FB6B90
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

static inline bool HasText_140FB6B90(const Text_140FB6B90* pText)
{
    if (!pText)
        return false;
    const char* sz = pText->CStr();
    return sz && *sz;
}

struct Object_140FB6B90
{
    char unk0x00[0x50];
    Text_140FB6B90* pFirst;                 // 0x50
    Text_140FB6B90* pSecond;                // 0x58
    char unk0x60;                           // 0x60
    bool bReady;                            // 0x61
    char unk0x62[0x68 - 0x62];
    RefCounted_140FB6B90* pPending;         // 0x68

    bool Update();
};

// Drops the pending object; true when ready or when both texts are set.
// 0x0000000140FB6B90
bool Object_140FB6B90::Update()
{
    RefCounted_140FB6B90* pObject = pPending;
    if (pObject)
    {
        pPending = nullptr;
        if (_InterlockedExchangeAdd(&pObject->nRefs, -1) == 1)
        {
            pObject->~RefCounted_140FB6B90();
            FreeBlock(pObject);
        }
    }
    return bReady || (HasText_140FB6B90(pFirst) && HasText_140FB6B90(pSecond));
}
