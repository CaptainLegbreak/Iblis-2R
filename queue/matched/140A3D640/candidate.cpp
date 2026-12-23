struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_140A565B0
{
    char aData[0x28];
};

void sub_0000000140A565B0(Element_140A565B0* pBegin, Element_140A565B0* pEnd);   // 0x0000000140A565B0

struct Buffer_140A3D6F0
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

struct Object_140A3D6F0
{
    char unk0x00[0x18];
    Buffer_140A3D6F0 tEntries;          // 0x18
    Buffer_140A3D6F0 tExtra;            // 0x30
};

void sub_0000000140A3D6F0(Object_140A3D6F0*); // 0x0000000140A3D6F0
extern const char g_00000001417320E0[]; // 0x00000001417320E0
struct Object_140A3D640{const void* vtable;char unknown[0x48];Object_140A3D6F0 nested;char gap[8];Buffer_140A3D6F0 entries,extra;};
// Inferred composition destructor, restoring the base vtable after owned members.
// 0x0000000140A3D640
void sub_0000000140A3D640(Object_140A3D640* self){if(self->extra.nCapacity>=0){auto data=self->extra.pData;sub_0000000140BB4BD0()->Free(data);self->extra.pData=nullptr;}auto p=(Element_140A565B0*)self->entries.pData;sub_0000000140A565B0(p, p+self->entries.nCount);if(self->entries.nCapacity>=0){auto data=self->entries.pData;sub_0000000140BB4BD0()->Free(data);self->entries.pData=nullptr;}sub_0000000140A3D6F0(&self->nested);self->vtable=g_00000001417320E0;}
