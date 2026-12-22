inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
class Allocator_1406882E0
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern char g_0000000141740470[];   // 0x0000000141740470

void* sub_00000001406732B0(void* pMemory, void* pArg1, void* pArg2);   // 0x00000001406732B0

struct String_140035890
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
};
// 0x000000014005CDA0
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);

struct String_1406882E0
{
    char* pText; unsigned long long nLength, nCapacity; char text[16];
    String_1406882E0() { nLength = 0; pText = text; nCapacity = 0x800000000000000FULL; pText[0] = 0; }
};

struct StringInit_1406882E0 : String_140035890
{
    StringInit_1406882E0(const char* p, unsigned long long n) { sub_000000014005CDA0(this, p, n); }
};

struct Base_1406882E0
{
    void* pVTable; char unk8[0x550];
    Base_1406882E0(void* pA, void* pB) { sub_00000001406732B0(this, pA, pB); pVTable = g_0000000141740470; }
};

struct Mid_1406882E0 : Base_1406882E0
{
    unsigned int n558;          // 0x558
    int n55C;                   // 0x55C
    int n560;                   // 0x560
    int n564;                   // 0x564
    unsigned long long n568;    // 0x568
    int n570;                   // 0x570
    StringInit_1406882E0 tNone; // 0x578
    StringInit_1406882E0 tClick;// 0x5A0
    Mid_1406882E0(void* pA, void* pB)
        : Base_1406882E0(pA, pB), n558(0x1000001), n55C(100), n560(200), n564(-1), n568(0), n570(50),
          tNone("none", 4), tClick("click", 5)
    {
    }
};

struct Object_1406882E0 : Mid_1406882E0
{
    bool b5C8;                  // 0x5C8
    int n5CC;                   // 0x5CC
    bool b5D0;                  // 0x5D0
    String_1406882E0 s5D8;      // 0x5D8
    unsigned long long n600;    // 0x600
    String_1406882E0 s608;      // 0x608
    String_1406882E0 s630;      // 0x630
    unsigned long long n658;    // 0x658
    unsigned long long n660;    // 0x660
    String_1406882E0 s668;      // 0x668
    unsigned long long n690;    // 0x690

    Object_1406882E0(void* pA, void* pB)
        : Mid_1406882E0(pA, pB), b5C8(false), n5CC(0), b5D0(false),
          n600(0), n658(0), n660(0), n690(0)
    {
    }
};

// Allocates a 0x698-byte object (4-byte aligned) and constructs it.
// 0x00000001406882E0
void* sub_00000001406882E0(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = reinterpret_cast<Allocator_1406882E0*>(g_0000000141A87F18)->Alloc(0x698, 4);
    if (pMemory)
        return new (pMemory) Object_1406882E0(pArg1, pArg2);
    return nullptr;
}
