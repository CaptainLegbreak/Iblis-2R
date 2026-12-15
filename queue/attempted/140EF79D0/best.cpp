struct SmallArray_00000001407ECC80
{
    unsigned int nBits;   // bits 0-30: size, bit 31: storage is on the heap
    union
    {
        struct
        {
            void* pHeap;               // 0x08
            int nHeapCapacity;         // 0x10
        };
        long long nInline;             // 0x08
    };

    SmallArray_00000001407ECC80() : nBits(0) {}
};

void sub_00000001407ECC80(SmallArray_00000001407ECC80* pArray);   // 0x00000001407ECC80
void sub_00000001407F3920(SmallArray_00000001407ECC80* pArray, unsigned int nCapacity);   // 0x00000001407F3920

// Room for sixteen 16-byte entries after the array's own inline slot, kept as plain fields.
struct Inline_140EF79D0
{
    long long a00;
    long long a01;
    long long a02;
    long long a03;
    long long a04;
    long long a05;
    long long a06;
    long long a07;
    long long a08;
    long long a09;
    long long a0A;
    long long a0B;
    long long a0C;
    long long a0D;
    long long a0E;
    long long a0F;
    long long a10;
    long long a11;
    long long a12;
    long long a13;
    long long a14;
    long long a15;
    long long a16;
    long long a17;
    long long a18;
    long long a19;
    long long a1A;
    long long a1B;
    long long a1C;
    long long a1D;
    long long a1E;

    Inline_140EF79D0() {}
};

struct Container_140EF79D0
{
    char pad00[0x08];
    unsigned int nCount;            // 0x08
    char pad0C[0x14 - 0x0C];
    int nGeneration;                // 0x14
};

typedef void (*Visit_140EF79D0)(void* pObject, void* pContext);

struct Iterator_140EF79D0
{
    Container_140EF79D0* volatile pContainer;     // 0x00
    SmallArray_00000001407ECC80 tSeen;   // 0x08
    Inline_140EF79D0 tInline;            // 0x20
    void* pObject;                  // 0x118
    Visit_140EF79D0 pfnVisit;            // 0x120
    int nIndex;                     // 0x128
    int nGeneration;                // 0x12C

    Iterator_140EF79D0() {}

    ~Iterator_140EF79D0()
    {
        sub_00000001407ECC80(&tSeen);
    }
};

bool sub_0000000140EF7A70(Iterator_140EF79D0* pIterator);   // 0x0000000140EF7A70

inline void Begin_140EF79D0(Iterator_140EF79D0* pIterator, Container_140EF79D0* pContainer)
{
    pIterator->pContainer = pContainer;
    pIterator->pObject = nullptr;
    pIterator->pfnVisit = nullptr;
    pIterator->nIndex = 0;
    pIterator->nGeneration = pContainer->nGeneration;
    if (pIterator->pContainer->nCount > 0x10)
        sub_00000001407F3920(&pIterator->tSeen, pIterator->pContainer->nCount);
}

struct Owner_140EF79D0
{
    char pad00[0x60];
    void* pContext;                 // 0x60
    Container_140EF79D0 tContainer;      // 0x68
};

// Calls each entry's visitor with the owner's context.
// 0x0000000140EF79D0
bool sub_0000000140EF79D0(Owner_140EF79D0* pThis)
{
    Container_140EF79D0* pContainer = &pThis->tContainer;
    void* pContext = pThis->pContext;
    if (pThis->tContainer.nCount)
    {
        Iterator_140EF79D0 it;
        Begin_140EF79D0(&it, pContainer);
        while (sub_0000000140EF7A70(&it))
            it.pfnVisit(it.pObject, pContext);
    }
    return true;
}
