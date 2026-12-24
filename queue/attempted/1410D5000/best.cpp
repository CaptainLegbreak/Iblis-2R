struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Callable_1410D5000
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Function_1410D5000
{
    unsigned long long nWord;
    unsigned long long nCapture;
    ~Function_1410D5000()
    {
        Callable_1410D5000* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_1410D5000*)(nWord & ~1ull) : (Callable_1410D5000*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Object_1410D5000
{
    char aHeader[0x18];                     // 0x00
    Function_1410D5000 tCallback;           // 0x18
};

// 0x00000001410D5000
Object_1410D5000* sub_00000001410D5000(Object_1410D5000* pObject, unsigned int nFlags)
{
    pObject->tCallback.~Function_1410D5000();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
