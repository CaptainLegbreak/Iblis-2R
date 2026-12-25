struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_0000000141633A30[];   // 0x0000000141633A30

struct Owner_140186870
{
    const void* pVtbl;
};

void sub_00000001401865C0(void* pObject);   // 0x00000001401865C0
struct sub_0000000140186690_Obj;
void sub_0000000140186690(sub_0000000140186690_Obj* pThis);   // 0x0000000140186690
void sub_0000000140603E40(void* pObject);   // 0x0000000140603E40
// iblis: differs the tail callee is the matched base destructor, called with this in rcx

// A string whose capacity is negative while it uses its own inline buffer.
struct String_140186700
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~String_140186700()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_140186700
{
    void** volatile pVtbl;                  // 0x000
    char aUnk008[0x568 - 0x008];
    void* p568;                             // 0x568
    char aUnk570[0x580 - 0x570];
    char tPanel580[0x6C0 - 0x580];          // 0x580
    String_140186700 tString6C0;            // 0x6C0
    char aUnk6D8[0x718 - 0x6D8];
    char tMember718[0x990 - 0x718];         // 0x718
    String_140186700 tString990;            // 0x990
    char aUnk9A8[0x9E0 - 0x9A8];
    String_140186700 tString9E0;            // 0x9E0
    char aUnk9F8[0xA08 - 0x9F8];
    String_140186700 tStringA08;            // 0xA08
    char aUnkA20[0xA40 - 0xA20];
    String_140186700 tStringA40;            // 0xA40
};

// Destructor: frees the strings and members in reverse order, returns the buffer at +0x568 to the global allocator,
// then runs the base destructor.
// 0x0000000140186700
void sub_0000000140186700(Owner_140186870* pObject)
{
    Object_140186700* pThis = (Object_140186700*)pObject;
    pThis->pVtbl = g_0000000141633A30;
    pThis->tStringA40.~String_140186700();
    pThis->tStringA08.~String_140186700();
    pThis->tString9E0.~String_140186700();
    pThis->tString990.~String_140186700();
    sub_0000000140186690((sub_0000000140186690_Obj*)pThis->tMember718);
    pThis->tString6C0.~String_140186700();
    sub_00000001401865C0(pThis->tPanel580);
    if (pThis->p568)
        ((IAllocator_415AEB00*)((char*)&g_0000000141998D18))->Free(pThis->p568);
    sub_0000000140603E40(pThis);
}
