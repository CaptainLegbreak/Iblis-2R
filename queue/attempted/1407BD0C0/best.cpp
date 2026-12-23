// iblis: std:c++17
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment) noexcept;
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0() noexcept;   // 0x0000000140BB4BD0

struct PayloadInfo_14008F8C0
{
    unsigned long long nSize;               // 0x00
    unsigned long long nAlign;              // 0x08
    bool bInline;                           // 0x10
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct Target_1407C0940
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_14008F8C0* pInfo) noexcept;
    virtual void MoveTo(void* pWhere);
    virtual void CopyTo(void* pWhere) noexcept;
};

// A callable kept in place (bit 0 clear) or on the heap (bit 0 set; 1 alone is empty).
struct Callback_1407C0940
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Target_1407C0940* Get() const
    {
        return (*reinterpret_cast<const unsigned char*>(this) & 1) ? reinterpret_cast<Target_1407C0940*>(nValue & ~1ull) : (Target_1407C0940*)this;
    }
    Callback_1407C0940(const Callback_1407C0940& tSource)
    {
        nValue = 1;
        Target_1407C0940* pSource = tSource.Get();
        if (pSource)
        {
            PayloadInfo_14008F8C0 tInfo;
            pSource->GetInfo(&tInfo);
            const unsigned long long nSize = tInfo.nSize;
            const unsigned long long& nAlign = tInfo.nAlign;
            void* pWhere;
            if (tInfo.bInline && nSize <= 0x28 && nAlign <= 8)
                pWhere = this;
            else
                pWhere = sub_0000000140BB4BD0()->Allocate(nSize, 16);
            if (pWhere != this)
                nValue = (unsigned long long)pWhere | 1;
            pSource->CopyTo(pWhere);
        }
    }
    Callback_1407C0940(Callback_1407C0940&& tSource)
    {
        nValue = 1;
        sub_000000014008F8C0(&nValue, &tSource.nValue);
    }
    ~Callback_1407C0940()
    {
        Target_1407C0940* pTarget = (*reinterpret_cast<unsigned char*>(this) & 1) ? reinterpret_cast<Target_1407C0940*>(nValue & ~1ull) : reinterpret_cast<Target_1407C0940*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    Callback_1407C0940& operator=(Callback_1407C0940&& tSource)
    {
        this->~Callback_1407C0940();
        sub_000000014008F8C0(&nValue, &tSource.nValue);
        return *this;
    }
};

struct Optional_1407C0940
{
    union
    {
        Callback_1407C0940 tValue;          // 0x00
    };
    bool bHasValue;                         // 0x28

    Optional_1407C0940(const Callback_1407C0940& tSource)
    {
        bHasValue = true;
        new (&tValue) Callback_1407C0940(tSource);
    }
    Optional_1407C0940& operator=(Optional_1407C0940 tOther);
    ~Optional_1407C0940()
    {
        if (bHasValue)
            tValue.~Callback_1407C0940();
    }
    void Reset()
    {
        if (bHasValue)
            tValue.~Callback_1407C0940();
        bHasValue = false;
    }
    void Emplace(Callback_1407C0940&& tSource)
    {
        new (&tValue) Callback_1407C0940(static_cast<Callback_1407C0940&&>(tSource));
        bHasValue = true;
    }
};

void sub_00000001407C0940(Optional_1407C0940* pA, Optional_1407C0940* pB) noexcept;   // 0x00000001407C0940

extern Optional_1407C0940 g_0000000141E29F40[];   // 0x0000000141E29F40

inline Optional_1407C0940& Optional_1407C0940::operator=(Optional_1407C0940 tOther)
{
    sub_00000001407C0940(&tOther, this);
    return *this;
}

// Replaces the callback in a slot of the global table with a copy of the given one.
// 0x00000001407BD0C0
void sub_00000001407BD0C0(int nSlot, Callback_1407C0940 tCallback)
{
    Optional_1407C0940* pSlot = &g_0000000141E29F40[nSlot];
    Optional_1407C0940 tTemp(tCallback);
    sub_00000001407C0940(&tTemp, pSlot);
}
