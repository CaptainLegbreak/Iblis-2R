using U64 = unsigned long long;

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, U64 nSize);
extern "C" U64 __cdecl strlen(const char* text);
#pragma intrinsic(memcpy, strlen)

struct IAllocatorVtbl_1401436F0
{
    void* pSlots[4];
    void (*Free)(void* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_1401436F0* pVtbl;
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};
void sub_00000001405E0CC0(void* pName, float fVolume);   // 0x00000001405E0CC0

static inline void Free_1401436F0(void* pData)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    pAllocator->pVtbl->Free(pAllocator, pData);
}

struct Text32_1401436F0
{
    char* data;
    U64 size, capacity;
    char buffer[32];
    Text32_1401436F0(const char* text)
    {
        size = 0;
        data = buffer;
        capacity = 0x800000000000001full;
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
    ~Text32_1401436F0()
    {
        if (!(capacity & 0x8000000000000000ull))
        {
            char* old = data;
            Free_1401436F0(old);
        }
    }
};

// 0x00000001401436F0
void sub_00000001401436F0(void* pUnused, int* pValue)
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
    Text32_1401436F0 name("master");
    sub_00000001405E0CC0(&name, value);
}
