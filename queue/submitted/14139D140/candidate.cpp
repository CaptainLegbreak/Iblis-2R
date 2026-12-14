// Constructor: runs the base constructor, installs the vtable, points each pair of slot pointers at its own zeroed
// storage, copies a shared default, and clears the flags and the trailing pointers.
extern void* g_0000000141802B48[];   // 0x0000000141802B48
extern unsigned long long g_0000000141F71B00;   // 0x0000000141F71B00

struct Base_14139D140
{
    void** pVtbl;
    Base_14139D140();   // 0x0000000141358380
};

#pragma pack(push, 4)
struct Object_14139D140 : Base_14139D140
{
    Object_14139D140();
    long long n8;                   // 0x08
    long long n10;                  // 0x10
    long long* p18;                 // 0x18
    long long* p20;                 // 0x20
    long long n28;                  // 0x28
    long long n30;                  // 0x30
    long long* p38;                 // 0x38
    long long* p40;                 // 0x40
    int n48;                        // 0x48
    int n4C;                        // 0x4C
    int* p50;                       // 0x50
    int* p58;                       // 0x58
    char aPad60[0x08];              // 0x60
    void* p68;                      // 0x68
    char aPad70;                    // 0x70
    bool b71;                       // 0x71
    char aPad72[0x02];              // 0x72
    unsigned long long n74;         // 0x74
    bool b7C;                       // 0x7C
    void* p80;                      // 0x80
};
#pragma pack(pop)

// 0x000000014139D140
Object_14139D140::Object_14139D140()
{
    Object_14139D140* pThis = this;
    pThis->b7C = false;
    pThis->b71 = false;
    pThis->pVtbl = g_0000000141802B48;
    pThis->p18 = &pThis->n8;
    pThis->p20 = &pThis->n10;
    pThis->p38 = &pThis->n28;
    pThis->p40 = &pThis->n30;
    pThis->p50 = &pThis->n48;
    pThis->p58 = &pThis->n4C;
    *pThis->p20 = 0;
    *pThis->p40 = 0;
    *pThis->p58 = 0;
    unsigned long long nDefault = g_0000000141F71B00;
    *pThis->p18 = 0;
    *pThis->p38 = 0;
    *pThis->p50 = 0;
    pThis->n74 = nDefault;
    pThis->p80 = 0;
    pThis->p68 = 0;
}
