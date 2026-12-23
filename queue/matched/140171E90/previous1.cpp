using U64 = unsigned long long;

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, U64 nSize);
extern "C" U64 __cdecl strlen(const char* text);
#pragma intrinsic(memcpy, strlen)

struct IAllocatorVtbl_140171E90
{
    void* pSlots[4];
    void (*Free)(void* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_140171E90* pVtbl;
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_14005CEC0;
void sub_000000014005CEC0(String_14005CEC0* pString, U64 nRequired);   // 0x000000014005CEC0
void sub_0000000140650590(void* pName, float fVolume);   // 0x0000000140650590

static inline void Free_140171E90(void* pData)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    pAllocator->pVtbl->Free(pAllocator, pData);
}

struct Text32_140171E90
{
    char* data;
    U64 size, capacity;
    char buffer[32];
    Text32_140171E90(const char* text)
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
            sub_000000014005CEC0(reinterpret_cast<String_14005CEC0*>(this), n);
            if (n)
                memcpy(data, text, n);
        }
        else
        {
            n = 0;
            capacity = 0x800000000000001full;
            sub_000000014005CEC0(reinterpret_cast<String_14005CEC0*>(this), 0);
        }
        data[n] = 0;
        size = n;
    }
    ~Text32_140171E90()
    {
        if (!(capacity & 0x8000000000000000ull))
        {
            char* old = data;
            Free_140171E90(old);
        }
    }
};

// 0x0000000140171E90
void sub_0000000140171E90(void* pUnused, int* pValue)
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
    Text32_140171E90 name("master");
    sub_0000000140650590(&name, value);
}
