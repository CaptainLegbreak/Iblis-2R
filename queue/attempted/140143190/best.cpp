using U64 = unsigned long long;

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, U64 nSize);
extern "C" U64 __cdecl strlen(const char* text);
#pragma intrinsic(memcpy, strlen)

struct IAllocatorVtbl_140143190
{
    void* pSlots[4];
    void (*Free)(void* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_140143190* pVtbl;
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};
void sub_00000001405E0CC0(void* pName, float fVolume);   // 0x00000001405E0CC0

static inline void Free_140143190(void* pData)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    pAllocator->pVtbl->Free(pAllocator, pData);
}

struct Text32_140143190
{
    char* data;
    U64 size, capacity;
    char buffer[32];
    Text32_140143190(const char* text)
    {
        size = 0;
        data = buffer;
        data[0] = 0;
        U64 n;
        if (*text)
        {
            n = strlen(text);
            capacity = 0x800000000000001full;
            (reinterpret_cast<String_1400357E0*>(this))->reserve(n);
            if (n)
                memcpy(data, text, n);
        }
        else
        {
            n = 0;
            capacity = 0x800000000000001full;
            (reinterpret_cast<String_1400357E0*>(this))->reserve(0);
        }
        data[n] = 0;
        size = n;
    }
    ~Text32_140143190()
    {
        if (!(capacity & 0x8000000000000000ull))
        {
            char* old = data;
            Free_140143190(old);
        }
    }
};

struct Names_140143190
{
    void* pUnused;                          // 0x00
    const char** ppNames;                   // 0x08
    U64 nCount;                             // 0x10
};

// Sets the volume of every sound category the slider names, from the slider's percent clamped to 0..1.
// 0x0000000140143190
void sub_0000000140143190(Names_140143190* pNames, int* pValue)
{
    const float oneHome = 1.0f;
    const float zero = 0.0f;
    float ratio = static_cast<float>(*pValue) / 100.0f;
    const float ratioHome = ratio;
    float value;
    if (ratio < zero)
        value = zero;
    else
    {
        const volatile float* selected = ratio > 1.0f ? &oneHome : &ratioHome;
        value = *selected;
    }
    for (const char** ppName = pNames->ppNames, **ppEnd = pNames->ppNames + pNames->nCount; ppName != ppEnd; ++ppName)
    {
        Text32_140143190 name(*ppName);
        sub_00000001405E0CC0(&name, value);
    }
}
