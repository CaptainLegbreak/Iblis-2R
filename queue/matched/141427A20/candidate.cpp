void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes);   // 0x0000000140752EC0

// The engine's byte vector (MSVC layout) on the engine allocator.
struct Bytes_141427A20
{
    char* pBegin;                 // 0x00
    char* pEnd;                   // 0x08
    char* pCapacity;              // 0x10

    Bytes_141427A20() : pBegin(0), pEnd(0), pCapacity(0) {}
    Bytes_141427A20& operator=(Bytes_141427A20&& tOther);   // 0x00000001413DC840

    ~Bytes_141427A20()
    {
        if (pBegin)
        {
            sub_0000000140752EC0(pBegin, pCapacity - pBegin);
            pEnd = 0;
            pCapacity = 0;
            pBegin = 0;
        }
    }
};

// The engine's string (MSVC layout): 16-byte local buffer, size, capacity.
struct Text_141427A20
{
    char aBuffer[16];             // 0x00, or the heap pointer when nCapacity >= 16
    unsigned long long nSize;     // 0x10
    unsigned long long nCapacity; // 0x18

    ~Text_141427A20()
    {
        if (nCapacity >= 0x10)
            sub_0000000140752EC0(*(char**)aBuffer, nCapacity + 1);
    }
};

struct Owned_141427AF0
{
    virtual void Slot0();
    virtual ~Owned_141427AF0();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual Text_141427A20 GetText();       // 0x38
};

Bytes_141427A20 sub_0000000141441710(const Text_141427A20& tText);   // 0x0000000141441710
void sub_00000001413DC840(Bytes_141427A20* pDst, Bytes_141427A20* pSrc);   // 0x00000001413DC840

extern const char g_00000001417302F0[];   // 0x00000001417302F0

struct Object_141427AF0
{
    const void* pVtbl;            // 0x00
    Owned_141427AF0* pOwned;      // 0x08
    Bytes_141427A20 tBytes;       // 0x10

    Object_141427AF0(Owned_141427AF0* pOwnedObject);
};

// Constructor: takes ownership of the object and keeps the bytes it converts its text to.
// 0x0000000141427A20
Object_141427AF0::Object_141427AF0(Owned_141427AF0* pOwnedObject)
    : pVtbl(g_00000001417302F0), pOwned(pOwnedObject), tBytes()
{
    tBytes = sub_0000000141441710(pOwned->GetText());
}
