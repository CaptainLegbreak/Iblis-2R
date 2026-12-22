// Destroys a state object: its arrays in reverse order of declaration, each freed when it owns its storage.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_140543EE0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10: negative when the storage is not owned

    __forceinline ~Array_140543EE0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};
struct Array;
void sub_00000001405332E0(Array* self);   // 0x00000001405332E0
struct Array_140545960;
void sub_0000000140545960(Array_140545960* pArray);   // 0x0000000140545960
struct Array_1405459D0;
void sub_00000001405459D0(Array_1405459D0* pArray);   // 0x00000001405459D0
struct Element_1405381C0
{
    char a[0x18];
};
void sub_00000001405381C0(Element_1405381C0* pFirst, Element_1405381C0* pLast);   // 0x00000001405381C0

struct Elements_140543EE0
{
    Element_1405381C0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Elements_140543EE0()
    {
        sub_00000001405381C0(pData, pData + nCount);
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};
struct Shared_140543EE0
{
    char a[0x18];
    __forceinline ~Shared_140543EE0() { sub_00000001405332E0((Array*)this); }
};
struct Bodies_140543EE0
{
    char a[0x18];
    __forceinline ~Bodies_140543EE0() { sub_0000000140545960((Array_140545960*)this); }
};
struct Parts_140543EE0
{
    char a[0x18];
    __forceinline ~Parts_140543EE0() { sub_00000001405459D0((Array_1405459D0*)this); }
};
struct Object_140543EE0
{
    char unk0x000[0x8];
    Elements_140543EE0 t008;                // 0x008
    char unk0x020[0x8];
    Elements_140543EE0 t028;                // 0x028
    char unk0x040[0x8];
    Parts_140543EE0 t048;                   // 0x048
    char unk0x060[0x8];
    Bodies_140543EE0 t068;                  // 0x068
    char unk0x080[0x8];
    Array_140543EE0 t088;                   // 0x088
    Array_140543EE0 t0A0;                   // 0x0A0
    char unk0x0B8[0x190];
    Array_140543EE0 t248;                   // 0x248
    char unk0x260[0xC80];
    Array_140543EE0 tEE0;                   // 0xEE0
    char unk0xEF8[0x8];
    Array_140543EE0 tF00;                   // 0xF00
    char unk0xF18[0x10];
    Array_140543EE0 tF28;                   // 0xF28
    char unk0xF40[0x60];
    Shared_140543EE0 tFA0;                  // 0xFA0

    ~Object_140543EE0();
};

// 0x0000000140543EE0
Object_140543EE0::~Object_140543EE0()
{
}
