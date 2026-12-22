// make_shared of a copy of a generated message: allocates the control block with the message in place, copies the
// other message into it and returns the shared pointer.
struct IAllocator { virtual void Slot0(); virtual void* Alloc(unsigned long long, unsigned long long); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
struct DefaultAllocator { const void* pVtbl; };
extern const char g_0000000141788AB8[];        // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;    // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;         // 0x0000000141F2E780
inline IAllocator* GetAllocator_1414DF900()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = (IAllocator*)&g_0000000141F2E6B8;
    }
    return g_0000000141F2E780;
}
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct sub_00000001415167D0_Msg;
void sub_00000001415167D0(sub_00000001415167D0_Msg*);   // 0x00000001415167D0

struct Message_00000001415180E0
{
    void MergeFrom(const Message_00000001415180E0& from);   // 0x00000001415180E0
};

extern const char g_0000000141820868[];   // 0x0000000141820868
struct String_140035890
{
    char* pData;
    unsigned long long nSize, nCapacity;
    char aBuffer[16];
    String_140035890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000full; pData[0] = 0; }
};
struct Base_1414DF900
{
    const void* table;
    Base_1414DF900() { table = g_0000000141820868; }
};
struct Message_1414DF900 : Base_1414DF900
{
    String_140035890 text;
    char tail[0xa8 - 0x30];

    Message_1414DF900(const Message_1414DF900& from)
    {
        sub_00000001415167D0(reinterpret_cast<sub_00000001415167D0_Msg*>(this));
        reinterpret_cast<Message_00000001415180E0*>(this)->MergeFrom(reinterpret_cast<const Message_00000001415180E0&>(from));
    }
};

extern const char g_00000001417320F0[];   // 0x00000001417320F0

struct RefCountObj_1414DF900
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    union { Message_1414DF900 tObject; };   // 0x10

    RefCountObj_1414DF900(const Message_1414DF900& from)
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
        new (&tObject) Message_1414DF900(from);
    }
};

struct SharedPtr_1414DF900
{
    Message_1414DF900* pObject;
    RefCountObj_1414DF900* pRep;
};

// 0x00000001414DF900
SharedPtr_1414DF900 sub_00000001414DF900(const Message_1414DF900& from)
{
    void* pMemory = GetAllocator_1414DF900()->Alloc(0xb8, 0x10);
    RefCountObj_1414DF900* pRep = new (pMemory) RefCountObj_1414DF900(from);
    SharedPtr_1414DF900 tResult;
    tResult.pObject = &pRep->tObject;
    tResult.pRep = pRep;
    return tResult;
}
