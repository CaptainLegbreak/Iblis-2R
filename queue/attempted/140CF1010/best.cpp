#define IBLIS_NOINLINE __declspec(noinline)
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_0000000140C0A940(void* pMember);   // 0x0000000140C0A940
void sub_0000000140CF2C50(void* pMember);   // 0x0000000140CF2C50
struct List_0000000140D1E7E0;
void sub_0000000140CF2BE0(List_0000000140D1E7E0* pList);   // 0x0000000140CF2BE0

struct Array_140CF2B40
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
};

struct Object_140CF2B40
{
    char _unk0x00[0x18];
    char aMember18[0x28];                   // 0x18, a List_0000000140D1E7E0
    Array_140CF2B40 tArray;                 // 0x40
    char _unk0x58[0x08];
    char aMember60[0x20];                   // 0x60
    char aMember80[0x18];                   // 0x80
};

// 0x0000000140CF2B40
static IBLIS_NOINLINE void OwnedDestroy_140CF1010(void* pUnused, Object_140CF2B40* pObject)
{
    if (!pObject)
        return;
    sub_0000000140C0A940(pObject->aMember80);
    sub_0000000140CF2C50(pObject->aMember60);
    if (pObject->tArray.nCapacity >= 0)
    {
        void* pData = pObject->tArray.pData;
        sub_0000000140BB4BD0()->Free(pData);
        pObject->tArray.pData = 0;
    }
    sub_0000000140CF2BE0(reinterpret_cast<List_0000000140D1E7E0*>(pObject->aMember18));
    GetAllocator()->Free(pObject);
}

struct sub_000000014005CBF0_Handle{void* handle;void* unknown;long long id;};
void sub_000000014005CBF0(sub_000000014005CBF0_Handle*); // 0x000000014005CBF0
struct String_140CF1010{char data[40];};
struct Widget_14066E3D0;


void sub_000000014066E3D0(Widget_14066E3D0*); // 0x000000014066E3D0
void sub_000000014005F410(void*,unsigned long long); // 0x000000014005F410
// iblis: differs observed delete call passes pointer RCX and size0x400 EDX; legacy empty autogen void() omits them.
struct Allocator_140CF1010{virtual void a();virtual void b();virtual void c();virtual void d();virtual void Free(void*);};
extern char g_0000000141A87F18[]; // 0x0000000141A87F18
struct Object_140CF1010{char unknown[0x168];Object_140CF2B40* owned;char gap[8];String_140CF1010 strings[15];};
// Inferred deleting derived-widget destructor; reverse array cleanup then owned/base cleanup.
// 0x0000000140CF1010
Object_140CF1010* sub_0000000140CF1010(Object_140CF1010* self,unsigned flags){auto p=self->strings+15;for(unsigned long long count=15;count;--count){--p;sub_000000014005CBF0((sub_000000014005CBF0_Handle*)p);}if(self->owned)OwnedDestroy_140CF1010(self,self->owned);sub_000000014066E3D0((Widget_14066E3D0*)self);if(flags&1){if(flags&4)sub_000000014005F410(self,0x400);else ((Allocator_140CF1010*)g_0000000141A87F18)->Free(self);}return self;}

