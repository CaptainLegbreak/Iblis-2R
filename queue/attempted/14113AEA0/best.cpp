struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x140BB4BD0
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x14005F1C0
extern void* g_0000000141717548[];   // 0x141717548
extern void* g_00000001417C56F8[];   // 0x1417C56F8
void sub_000000014113B180(void* pDest, void* pSource);   // 0x14113B180
void sub_0000000141226EB0(void* pSource);   // 0x141226EB0

struct Source_14113AEA0
{
    void* pField00;                 // 0x00
    unsigned short nField08;        // 0x08
    char aPad0A[6];
    char aStorage[0x60];            // 0x10 .. 0x70
    void* pField70;                 // 0x70
};

struct Built_14113AEA0
{
    void* pVtbl;                    // 0x00
    void* pField08;                 // 0x08
    unsigned short nField10;        // 0x10
    char aPad12[6];
    char aStorage[0x60];            // 0x18 .. 0x78
    void* pField78;                 // 0x78
    Built_14113AEA0(Source_14113AEA0* pSource)
    {
        pVtbl = g_0000000141717548;
        pField08 = pSource->pField00;
        nField10 = pSource->nField08;
        sub_000000014113B180(aStorage, pSource->aStorage);
        pField78 = pSource->pField70;
        pVtbl = g_00000001417C56F8;
    }
};

inline void* operator new(unsigned long long, void* pMemory) { return pMemory; }

// 0x000000014113AEA0
Tagged14005F1C0* sub_000000014113AEA0(Tagged14005F1C0* self, Source_14113AEA0* source)
{
    self->nValue = 1;
    auto memory = static_cast<Built_14113AEA0*>(sub_0000000140BB4BD0()->Allocate(0x80, 16));
    if (static_cast<void*>(memory) != self)
        self->nValue = reinterpret_cast<unsigned long long>(memory) | 1;
    new (memory) Built_14113AEA0(source);
    void* p;
    if ((unsigned long long)source->aStorage[0x30] & 1)
        p = reinterpret_cast<void*>(*reinterpret_cast<unsigned long long*>(&source->aStorage[0x30]) & ~1ull);
    else
        p = &source->aStorage[0x30];
    if (p)
    {
        reinterpret_cast<void(*)(void*, int)>((*reinterpret_cast<void***>(p))[0])(p, 0);
        sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(&source->aStorage[0x30]));
    }
    sub_0000000141226EB0(&source->aStorage[0]);
    return self;
}
