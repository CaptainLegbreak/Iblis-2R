struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_000000014171FCA8[];   // 0x000000014171FCA8

struct Owner_1401C8C90
{
    const void* pVtbl;
};

void sub_00000001401C89E0(void* pObject);   // 0x00000001401C89E0
struct sub_00000001401C8AB0_Obj;
void sub_00000001401C8AB0(sub_00000001401C8AB0_Obj* pThis);   // 0x00000001401C8AB0
void sub_00000001406736F0(void* pObject);   // 0x00000001406736F0
// iblis: differs the tail callee is the matched base destructor, called with this in rcx

// A string whose capacity is negative while it uses its own inline buffer.
struct String_1401C8B20
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~String_1401C8B20()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_1401C8B20
{
    void** volatile pVtbl;                  // 0x000
    char aUnk008[0x568 - 0x008];
    void* p568;                             // 0x568
    char aUnk570[0x580 - 0x570];
    char tPanel580[0x6C0 - 0x580];          // 0x580
    String_1401C8B20 tString6C0;            // 0x6C0
    char aUnk6D8[0x718 - 0x6D8];
    char tMember718[0x990 - 0x718];         // 0x718
    String_1401C8B20 tString990;            // 0x990
    char aUnk9A8[0x9E0 - 0x9A8];
    String_1401C8B20 tString9E0;            // 0x9E0
    char aUnk9F8[0xA08 - 0x9F8];
    String_1401C8B20 tStringA08;            // 0xA08
    char aUnkA20[0xA40 - 0xA20];
    String_1401C8B20 tStringA40;            // 0xA40
};

// Destructor: frees the strings and members in reverse order, returns the buffer at +0x568 to the global allocator,
// then runs the base destructor.
// 0x00000001401C8B20
void sub_00000001401C8B20(Owner_1401C8C90* pObject)
{
    Object_1401C8B20* pThis = (Object_1401C8B20*)pObject;
    pThis->pVtbl = g_000000014171FCA8;
    pThis->tStringA40.~String_1401C8B20();
    pThis->tStringA08.~String_1401C8B20();
    pThis->tString9E0.~String_1401C8B20();
    pThis->tString990.~String_1401C8B20();
    sub_00000001401C8AB0((sub_00000001401C8AB0_Obj*)pThis->tMember718);
    pThis->tString6C0.~String_1401C8B20();
    sub_00000001401C89E0(pThis->tPanel580);
    if (pThis->p568)
        ((IAllocator_415AEB00*)((char*)&g_0000000141A87F18))->Free(pThis->p568);
    sub_00000001406736F0(pThis);
}
