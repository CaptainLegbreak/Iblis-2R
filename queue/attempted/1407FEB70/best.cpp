extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_1407FEB70
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

void sub_000000014061D0E0(Shared_1407FEB70** ppSlot, Shared_1407FEB70* pValue); // 0x000000014061D0E0

// A reference to a shared, reference-counted object.
struct Ref_1407FEB70
{
    Shared_1407FEB70* pShared;

    Ref_1407FEB70() : pShared(nullptr) {}
    Ref_1407FEB70(Ref_1407FEB70&& tOther)
    {
        pShared = tOther.pShared;
        tOther.pShared = nullptr;
        sub_000000014061D0E0(&tOther.pShared, nullptr);
    }
    ~Ref_1407FEB70()
    {
        Shared_1407FEB70* p = pShared;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
    Ref_1407FEB70& operator=(Ref_1407FEB70&& tOther)
    {
        Shared_1407FEB70* p = pShared;
        pShared = tOther.pShared;
        tOther.pShared = p;
        sub_000000014061D0E0(&tOther.pShared, nullptr);
        return *this;
    }
};

struct String_1407E4900;
String_1407E4900* sub_00000001407E4900(String_1407E4900* pString, const char* pText);   // 0x00000001407E4900

// Sets the name to "(User Thread Pool)".
// 0x00000001407FEB70
void sub_00000001407FEB70(void* pThis, Ref_1407FEB70* pName)
{
    Ref_1407FEB70 tText;
    Ref_1407FEB70 tName(static_cast<Ref_1407FEB70&&>(*reinterpret_cast<Ref_1407FEB70*>(
        sub_00000001407E4900(reinterpret_cast<String_1407E4900*>(&tText), "(User Thread Pool)"))));
    *pName = static_cast<Ref_1407FEB70&&>(tName);
}
