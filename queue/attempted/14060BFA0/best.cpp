class Allocator_000000014060BFA0
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
extern char g_0000000141998D18[];   // 0x0000000141998D18
extern const char g_0000000141652A20[];   // 0x0000000141652A20
extern const char g_0000000141568C30[];   // 0x0000000141568C30

void* sub_00000001405FD100(void* pThis, void* pArg1, void* pArg2);   // 0x00000001405FD100
void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0

struct String_14060BFA0
{
    char* pData;
    char data[0x20];
};

struct Handle_14060BFA0
{
    unsigned int nIndex;
    unsigned int nGeneration;
};
struct HandleRef_14060BFA0
{
    unsigned long long nValue;
    HandleRef_14060BFA0() : nValue(0) {}
    ~HandleRef_14060BFA0() { nValue = 0; }
};

struct Object_000000014060BFA0
{
    const void* pVtbl;                      // 0x000
    char pad008[0x940];
    Handle_14060BFA0 t948;                  // 0x948
    char pad950[0xA88 - 0x950];
    bool bA88;                              // 0xA88
    int nA8C;                               // 0xA8C
    long long nA90;                         // 0xA90
    int nA98;                               // 0xA98
    int nA9C;                               // 0xA9C
    long long nAA0;                         // 0xAA0
    int nAA8;                               // 0xAA8
    String_14060BFA0 sFirst;                // 0xAB0
    String_14060BFA0 sSecond;               // 0xAD8
    float aColor[4];                        // 0xB00
};

// Allocates a 0xB10-byte widget (4-byte aligned), runs the base constructor, then sets its own vtable, its
// unset ids (-1), two empty strings and a white colour.
// 0x000000014060BFA0
Object_000000014060BFA0* sub_000000014060BFA0(void* pUnused, void* pArg1, void* pArg2)
{
    Object_000000014060BFA0* pObject = static_cast<Object_000000014060BFA0*>(reinterpret_cast<Allocator_000000014060BFA0*>(g_0000000141998D18)->Alloc(0xB10, 4));
    if (pObject)
    {
        sub_00000001405FD100(pObject, pArg1, pArg2);
        pObject->bA88 = false;
        pObject->pVtbl = g_0000000141652A20;
        pObject->nA8C = 0;
        pObject->nA90 = -1;
        pObject->nA98 = -1;
        pObject->nA9C = 0;
        pObject->nAA0 = -1;
        pObject->nAA8 = -1;
        sub_000000014005CDB0(&pObject->sFirst, g_0000000141568C30, 0);
        sub_000000014005CDB0(&pObject->sSecond, g_0000000141568C30, 0);
        pObject->aColor[0] = 1.0f;
        Handle_14060BFA0 tNone;
        tNone.nIndex = 0;
        pObject->t948 = tNone;
        pObject->aColor[1] = 1.0f;
        pObject->aColor[2] = 1.0f;
        pObject->aColor[3] = 1.0f;
        return pObject;
    }
    return nullptr;
}
