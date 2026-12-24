// make_shared of a copy of a generated message: allocates the control block with the message in place, copies the
// other message into it and returns the shared pointer.
struct IAllocator { virtual void Slot0(); virtual void* Alloc(unsigned long long, unsigned long long); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
struct DefaultAllocator { const void* pVtbl; };
extern const char g_000000014169B820[];        // 0x000000014169B820
extern DefaultAllocator g_0000000141E3F448;    // 0x0000000141E3F448
extern IAllocator* g_0000000141E3F510;         // 0x0000000141E3F510
inline IAllocator* GetAllocator_1414512D0()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = (IAllocator*)&g_0000000141E3F448;
    }
    return g_0000000141E3F510;
}
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct sub_0000000141488190_Msg;
void sub_0000000141488190(sub_0000000141488190_Msg*);   // 0x0000000141488190

struct Message_0000000141489AA0
{
    void MergeFrom(const Message_0000000141489AA0& from);   // 0x0000000141489AA0
};

extern const char g_00000001417339E8[];   // 0x00000001417339E8
struct String_1400357E0
{
    char* pData;
    unsigned long long nSize, nCapacity;
    char aBuffer[16];
    String_1400357E0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000full; pData[0] = 0; }
};
struct Base_1414512D0
{
    const void* table;
    Base_1414512D0() { table = g_00000001417339E8; }
};
struct Message_1414512D0 : Base_1414512D0
{
    String_1400357E0 text;
    char tail[0xa8 - 0x30];

    Message_1414512D0(const Message_1414512D0& from)
    {
        sub_0000000141488190(reinterpret_cast<sub_0000000141488190_Msg*>(this));
        reinterpret_cast<Message_0000000141489AA0*>(this)->MergeFrom(reinterpret_cast<const Message_0000000141489AA0&>(from));
    }
};

extern const char g_0000000141645AF8[];   // 0x0000000141645AF8

struct RefCountObj_1414512D0
{
    const void* pVtbl;            // 0x00
    volatile long nUses;          // 0x08
    volatile long nWeaks;         // 0x0C
    union { Message_1414512D0 tObject; };   // 0x10

    RefCountObj_1414512D0(const Message_1414512D0& from)
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_0000000141645AF8;
        new (&tObject) Message_1414512D0(from);
    }
};

struct SharedPtr_1414512D0
{
    Message_1414512D0* pObject;
    RefCountObj_1414512D0* pRep;
};

// 0x00000001414512D0
SharedPtr_1414512D0 sub_00000001414512D0(const Message_1414512D0& from)
{
    void* pMemory = GetAllocator_1414512D0()->Alloc(0xb8, 0x10);
    RefCountObj_1414512D0* pRep = new (pMemory) RefCountObj_1414512D0(from);
    SharedPtr_1414512D0 tResult;
    tResult.pObject = &pRep->tObject;
    tResult.pRep = pRep;
    return tResult;
}
