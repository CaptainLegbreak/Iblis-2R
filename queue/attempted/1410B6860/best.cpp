struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x140B3AC60
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x14005EF70
extern void* g_000000014162B7F8[];   // 0x14162B7F8
extern void* g_00000001416D8110[];   // 0x1416D8110
void sub_00000001410B6B40(void* pDest, void* pSource);   // 0x1410B6B40
void sub_00000001411A2640(void* pSource);   // 0x1411A2640

struct Source_1410B6860
{
    void* pField00;                 // 0x00
    unsigned short nField08;        // 0x08
    char aPad0A[6];
    char aStorage[0x60];            // 0x10 .. 0x70
    void* pField70;                 // 0x70
};

struct Built_1410B6860
{
    void* pVtbl;                    // 0x00
    void* pField08;                 // 0x08
    unsigned short nField10;        // 0x10
    char aPad12[6];
    char aStorage[0x60];            // 0x18 .. 0x78
    void* pField78;                 // 0x78
    Built_1410B6860(Source_1410B6860* pSource)
    {
        pVtbl = g_000000014162B7F8;
        pField08 = pSource->pField00;
        nField10 = pSource->nField08;
        sub_00000001410B6B40(aStorage, pSource->aStorage);
        pField78 = pSource->pField70;
        pVtbl = g_00000001416D8110;
    }
};

inline void* operator new(unsigned long long, void* pMemory) { return pMemory; }

// 0x00000001410B6860
Tagged14005F1C0* sub_00000001410B6860(Tagged14005F1C0* self, Source_1410B6860* source)
{
    self->nValue = 1;
    auto memory = static_cast<Built_1410B6860*>(sub_0000000140B3AC60()->Allocate(0x80, 16));
    if (static_cast<void*>(memory) != self)
        self->nValue = reinterpret_cast<unsigned long long>(memory) | 1;
    new (memory) Built_1410B6860(source);
    void* p;
    if ((unsigned long long)source->aStorage[0x30] & 1)
        p = reinterpret_cast<void*>(*reinterpret_cast<unsigned long long*>(&source->aStorage[0x30]) & ~1ull);
    else
        p = &source->aStorage[0x30];
    if (p)
    {
        reinterpret_cast<void(*)(void*, int)>((*reinterpret_cast<void***>(p))[0])(p, 0);
        sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(&source->aStorage[0x30]));
    }
    sub_00000001411A2640(&source->aStorage[0]);
    return self;
}
