extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Obj_140B64BB0
{
    char pad_000[0x20];
    void* p20;                  // +0x20
    char pad_028[0x268];        // +0x28 .. +0x28f
    void* p290;                 // +0x290
    unsigned char shift;        // +0x298
    char pad_299[7];            // +0x299 .. +0x29f
    unsigned long long mask;    // +0x2a0
    unsigned char flag;         // +0x2a8
    char pad_2a9[7];            // +0x2a9 .. +0x2af
    char storage;               // +0x2b0
};

struct RefCounted_140B64BB0
{
    void** vtable;              // +0
    volatile long refs;         // +8
};

extern "C" void* sub_0000000140B6A0B0(void* self, void** out, int idx, void* ctx, int one, int* status, unsigned char mode, void* extra); // 0x0000000140b6a0b0
extern "C" int sub_0000000140B613F0(void* self, void** object, unsigned long long offset, unsigned int count, void* arg2, void* pKey, unsigned long long a7, unsigned long long a8); // 0x0000000140b613f0
extern "C" void sub_0000000140BD1C10(const char* module, int line, const char* func, int expr, const char* message); // 0x0000000140bd1c10

// 0x0000000140B64BB0
int sub_0000000140B64BB0(Obj_140B64BB0* pThis, void* pArg2, unsigned long long start,
                          unsigned int count, unsigned long long arg5,
                          unsigned long long arg6, unsigned long long arg7)
{
    if (pThis->flag != 0)
        return 5;

    unsigned char shift = pThis->shift;
    unsigned int startIndex = (unsigned int)(start >> shift);
    unsigned int endIndex;
    if (count != 0)
        endIndex = (unsigned int)((start - 1 + count) >> shift);
    else
        endIndex = startIndex;

    if (startIndex >= 0x3ff || endIndex != startIndex)
    {
        sub_0000000140BD1C10("casc", 4, "<>", 0, "requested span is outside segment boundaries");
        return 10;
    }

    if (count == 0)
        return 0;

    struct alignas(16) Tmp { void* p; void* q; };
    struct alignas(16) Frame { void* extra; Tmp tmp; };
    Frame f;
    void* slot; *(int*)&slot = 0;
    sub_0000000140B6A0B0(&pThis->storage, (void**)&f.tmp, (int)startIndex, pThis->p290, 1, (int*)&slot, 2, pThis->p20);
    int result;
    void* found = f.tmp.p;
    if (found == 0) {
        result = *(int*)&slot;
    } else {
        void* pObj = found;
        slot = found;
        _InterlockedExchangeAdd((long*)((char*)pObj + 8), 1);
        result = sub_0000000140B613F0((char*)pThis + 8, (void**)&slot, start & pThis->mask, count, pArg2, (void*)&arg5, arg6, arg7);
        if (_InterlockedExchangeAdd((long*)((char*)pObj + 8), -1) == 1) { void* rel = f.tmp.p; void (*pRelease)(void*) = (void (*)(void*))(*(void***)rel)[1]; pRelease(rel); }
    }
    return result;
}
