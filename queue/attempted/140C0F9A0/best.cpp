struct IAllocator_415AEB00;
struct AllocVtbl { void* f[4]; void (*Free)(IAllocator_415AEB00* self, void* p); };
struct IAllocator_415AEB00 { AllocVtbl* pVtbl; };
struct sub_0000000140069E80_Slot;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_000000014005F1C0(sub_0000000140069E80_Slot* pSlot);   // 0x000000014005F1C0

class Owned
{
public:
    virtual void Destroy(int bFree);
};
struct Obj
{
    unsigned long long nOwned;
    char pad[0x20];
    void* pBuffer;
    char pad2[8];
    long long nCapacity;
    Owned* Get() { if (*(const unsigned char*)this & 1) return (Owned*)(nOwned & ~1ull); return (Owned*)this; }
};

// 0x0000000140C0F9A0
void sub_0000000140C0F9A0(Obj* o)
{
    if (o->nCapacity >= 0)
    {
        void* p = o->pBuffer;
        IAllocator_415AEB00* a = sub_0000000140BB4BD0();
        a->pVtbl->Free(a, p);
    }
    Owned* h = o->Get();
    if (h)
    {
        h->Destroy(0);
        sub_000000014005F1C0((sub_0000000140069E80_Slot*)o);
    }
}
