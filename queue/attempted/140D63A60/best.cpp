// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);   // +0x08
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pHolder);   // 0x000000014005F1C0

struct Info_140D63A60
{
    unsigned long long nSize;
    unsigned long long nAlignment;
    bool bInlineAllowed;
};

struct Target_140D63A60
{
    virtual void Destroy(int nFlags);
    virtual void Slot1();
    virtual Info_140D63A60* GetInfo(Info_140D63A60* pInfo);
    virtual void Slot3();
    virtual void Clone(void* pWhere);
};

// A callable: its object inline, or on the heap when bit 0 of the first word is set.
struct Callable_140D63A60
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nWord;                   // 0x00
    };
    char aStorage[0x20];

    Target_140D63A60* Target() { return (*(unsigned char*)&nWord & 1) ? (Target_140D63A60*)(nWord & ~1ull) : (Target_140D63A60*)this; }

    void Assign(Callable_140D63A60* pSource)
    {
        if (pSource == this)
            return;
        Target_140D63A60* pOld = Target();
        if (pOld)
        {
            pOld->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
        Target_140D63A60* pTarget = pSource->Target();
        if (pTarget)
        {
            Info_140D63A60 tInfo;
            pTarget->GetInfo(&tInfo);
            unsigned long long nSize = tInfo.nSize;
            void* pWhere;
            if (tInfo.bInlineAllowed && nSize <= 0x28 && tInfo.nAlignment <= 8)
                pWhere = this;
            else
            {
                pWhere = sub_0000000140BB4BD0()->Alloc(nSize, 0x10);
                if (pWhere != this)
                    nWord = (unsigned long long)pWhere | 1;
            }
            pTarget->Clone(pWhere);
        }
    }
};

struct Object_140D63A60
{
    char aUnknown00[0x10];
    Callable_140D63A60 tCallback;                   // 0x10
};

// Sets the callback, unless the object already has one.
// 0x0000000140D63A60
bool sub_0000000140D63A60(Object_140D63A60* pObject, Callable_140D63A60* pCallback)
{
    if (pObject->tCallback.Target())
        return false;
    // non-original: a lambda around the code; the original probably inlined a helper here
    return [&]() -> bool
    {
    pObject->tCallback.Assign(pCallback);
    return true;
    }();
}
