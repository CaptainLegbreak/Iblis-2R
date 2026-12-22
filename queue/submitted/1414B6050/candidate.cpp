void sub_00000001407C3A90(void* pMemory, unsigned long long nBytes);   // 0x00000001407C3A90

// The engine's byte vector (MSVC layout) on the engine allocator.
struct Bytes_1414B6050
{
    char* pBegin;                 // 0x00
    char* pEnd;                   // 0x08
    char* pCapacity;              // 0x10

    Bytes_1414B6050() : pBegin(0), pEnd(0), pCapacity(0) {}
    Bytes_1414B6050& operator=(Bytes_1414B6050&& tOther);   // 0x000000014146AE80

    ~Bytes_1414B6050()
    {
        if (pBegin)
        {
            sub_00000001407C3A90(pBegin, pCapacity - pBegin);
            pEnd = 0;
            pCapacity = 0;
            pBegin = 0;
        }
    }
};

// The engine's string (MSVC layout): 16-byte local buffer, size, capacity.
struct Text_1414B6050
{
    char aBuffer[16];             // 0x00, or the heap pointer when nCapacity >= 16
    unsigned long long nSize;     // 0x10
    unsigned long long nCapacity; // 0x18

    ~Text_1414B6050()
    {
        if (nCapacity >= 0x10)
            sub_00000001407C3A90(*(char**)aBuffer, nCapacity + 1);
    }
};

struct Owned_1414B6120
{
    virtual void Slot0();
    virtual ~Owned_1414B6120();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual Text_1414B6050 GetText();       // 0x38
};

Bytes_1414B6050 sub_00000001414CFD40(const Text_1414B6050& tText);   // 0x00000001414CFD40
void sub_000000014146AE80(Bytes_1414B6050* pDst, Bytes_1414B6050* pSrc);   // 0x000000014146AE80

extern const char g_000000014181CF58[];   // 0x000000014181CF58

struct Object_1414B6120
{
    const void* pVtbl;            // 0x00
    Owned_1414B6120* pOwned;      // 0x08
    Bytes_1414B6050 tBytes;       // 0x10

    Object_1414B6120(Owned_1414B6120* pOwnedObject);
};

// Constructor: takes ownership of the object and keeps the bytes it converts its text to.
// 0x00000001414B6050
Object_1414B6120::Object_1414B6120(Owned_1414B6120* pOwnedObject)
    : pVtbl(g_000000014181CF58), pOwned(pOwnedObject), tBytes()
{
    tBytes = sub_00000001414CFD40(pOwned->GetText());
}
