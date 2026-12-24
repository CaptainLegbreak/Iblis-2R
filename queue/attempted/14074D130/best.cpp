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
IAllocator_415AEB00* sub_0000000140B3AC60() noexcept;   // 0x0000000140B3AC60

struct PayloadInfo_14007FF80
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
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

struct Target_140750110
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_14007FF80* pInfo) noexcept;
    virtual void MoveTo(void* pWhere);
    virtual void CopyTo(void* pWhere) noexcept;
};

// A callable kept in place (bit 0 clear) or on the heap (bit 0 set; 1 alone is empty).
struct Callback_140750110
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Target_140750110* Get() const
    {
        return (*reinterpret_cast<const unsigned char*>(this) & 1) ? reinterpret_cast<Target_140750110*>(nValue & ~1ull) : (Target_140750110*)this;
    }
    Callback_140750110(const Callback_140750110& tSource)
    {
        nValue = 1;
        Target_140750110* pSource = tSource.Get();
        if (pSource)
        {
            PayloadInfo_14007FF80 tInfo;
            pSource->GetInfo(&tInfo);
            const unsigned long long nSize = tInfo.nSize;
            const unsigned long long& nAlign = tInfo.nAlign;
            void* pWhere;
            if (tInfo.bInline && nSize <= 0x28 && nAlign <= 8)
                pWhere = this;
            else
                pWhere = sub_0000000140B3AC60()->Allocate(nSize, 16);
            if (pWhere != this)
                nValue = (unsigned long long)pWhere | 1;
            pSource->CopyTo(pWhere);
        }
    }
    Callback_140750110(Callback_140750110&& tSource)
    {
        nValue = 1;
        sub_000000014007FF80(&nValue, &tSource.nValue);
    }
    ~Callback_140750110()
    {
        Target_140750110* pTarget = (*reinterpret_cast<unsigned char*>(this) & 1) ? reinterpret_cast<Target_140750110*>(nValue & ~1ull) : reinterpret_cast<Target_140750110*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    Callback_140750110& operator=(Callback_140750110&& tSource)
    {
        this->~Callback_140750110();
        sub_000000014007FF80(&nValue, &tSource.nValue);
        return *this;
    }
};

struct Optional_140750110
{
    union
    {
        Callback_140750110 tValue;          // 0x00
    };
    bool bHasValue;                         // 0x28

    Optional_140750110(const Callback_140750110& tSource)
    {
        bHasValue = true;
        new (&tValue) Callback_140750110(tSource);
    }
    Optional_140750110& operator=(Optional_140750110 tOther);
    ~Optional_140750110()
    {
        if (bHasValue)
            tValue.~Callback_140750110();
    }
    void Reset()
    {
        if (bHasValue)
            tValue.~Callback_140750110();
        bHasValue = false;
    }
    void Emplace(Callback_140750110&& tSource)
    {
        new (&tValue) Callback_140750110(static_cast<Callback_140750110&&>(tSource));
        bHasValue = true;
    }
};

void sub_0000000140750110(Optional_140750110* pA, Optional_140750110* pB) noexcept;   // 0x0000000140750110

extern Optional_140750110 g_0000000141D3ACC0[];   // 0x0000000141D3ACC0

inline Optional_140750110& Optional_140750110::operator=(Optional_140750110 tOther)
{
    sub_0000000140750110(&tOther, this);
    return *this;
}

// Replaces the callback in a slot of the global table with a copy of the given one.
// 0x000000014074D130
void sub_000000014074D130(int nSlot, Callback_140750110 tCallback)
{
    Optional_140750110* pSlot = &g_0000000141D3ACC0[nSlot];
    Optional_140750110 tTemp(tCallback);
    sub_0000000140750110(&tTemp, pSlot);
}
