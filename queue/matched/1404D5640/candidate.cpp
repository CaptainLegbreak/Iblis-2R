// Destroys a state object: its arrays in reverse order of declaration, each freed when it owns its storage.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_1404D5640
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10: negative when the storage is not owned

    __forceinline ~Array_1404D5640()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};
struct Array;
void sub_00000001404C4A40(Array* self);   // 0x00000001404C4A40
struct Array_1404D7110;
void sub_00000001404D7110(Array_1404D7110* pArray);   // 0x00000001404D7110
struct Array_1404D7180;
void sub_00000001404D7180(Array_1404D7180* pArray);   // 0x00000001404D7180
struct Element_1404C9920
{
    char a[0x18];
};
void sub_00000001404C9920(Element_1404C9920* pFirst, Element_1404C9920* pLast);   // 0x00000001404C9920

struct Elements_1404D5640
{
    Element_1404C9920* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Elements_1404D5640()
    {
        sub_00000001404C9920(pData, pData + nCount);
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};
struct Shared_1404D5640
{
    char a[0x18];
    __forceinline ~Shared_1404D5640() { sub_00000001404C4A40((Array*)this); }
};
struct Bodies_1404D5640
{
    char a[0x18];
    __forceinline ~Bodies_1404D5640() { sub_00000001404D7110((Array_1404D7110*)this); }
};
struct Parts_1404D5640
{
    char a[0x18];
    __forceinline ~Parts_1404D5640() { sub_00000001404D7180((Array_1404D7180*)this); }
};
struct Object_1404D5640
{
    char unk0x000[0x8];
    Elements_1404D5640 t008;                // 0x008
    char unk0x020[0x8];
    Elements_1404D5640 t028;                // 0x028
    char unk0x040[0x8];
    Parts_1404D5640 t048;                   // 0x048
    char unk0x060[0x8];
    Bodies_1404D5640 t068;                  // 0x068
    char unk0x080[0x8];
    Array_1404D5640 t088;                   // 0x088
    Array_1404D5640 t0A0;                   // 0x0A0
    char unk0x0B8[0x190];
    Array_1404D5640 t248;                   // 0x248
    char unk0x260[0xC80];
    Array_1404D5640 tEE0;                   // 0xEE0
    char unk0xEF8[0x8];
    Array_1404D5640 tF00;                   // 0xF00
    char unk0xF18[0x10];
    Array_1404D5640 tF28;                   // 0xF28
    char unk0xF40[0x60];
    Shared_1404D5640 tFA0;                  // 0xFA0

    ~Object_1404D5640();
};

// 0x00000001404D5640
Object_1404D5640::~Object_1404D5640()
{
}
