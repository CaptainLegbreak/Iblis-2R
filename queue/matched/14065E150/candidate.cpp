// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

// A string of N bytes in all, moved by the shared string move.
template <int N>
struct Text_14065E150
{
    long long aData[N / 8];

    Text_14065E150& operator=(Text_14065E150&& tRight)
    {
        reinterpret_cast<String_140088E90*>(this)->MoveFrom(reinterpret_cast<String_140088E90&>(tRight));
        return *this;
    }
};

// An optional value: assignment copies or constructs the value, or clears it.
template <class T>
struct Optional_14065E150
{
    T tValue;
    bool bEngaged;

    Optional_14065E150& operator=(Optional_14065E150&& tOther)
    {
        T tCopy;
        bool bHas = tOther.bEngaged;
        if (bHas)
        {
            if (bEngaged)
            {
                tValue = tOther.tValue;
                return *this;
            }
            tCopy = tOther.tValue;
        }
        if (bHas)
        {
            tValue = tCopy;
            bEngaged = true;
        }
        else if (bEngaged)
            bEngaged = false;
        return *this;
    }
};

struct Quad_14065E150
{
    int a[4];
};

struct Record_14065E150
{
    Text_14065E150<0x218> tName;            // 0x000
    int n218;                               // 0x218
    Text_14065E150<0x28> tFirst;            // 0x220
    int n248;                               // 0x248
    Text_14065E150<0x28> tSecond;           // 0x250
    int n278;                               // 0x278
    Quad_14065E150 t27C;                    // 0x27C
    long long n290;                         // 0x290
    bool b298;                              // 0x298
    Optional_14065E150<long long> tOptional2A0;   // 0x2A0
    Optional_14065E150<long long> tOptional2B0;   // 0x2B0
    Optional_14065E150<long long> tOptional2C0;   // 0x2C0
    Optional_14065E150<long long> tOptional2D0;   // 0x2D0
    bool b2E0;                              // 0x2E0
};

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_14065E150(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// The record's move assignment (the compiler-made one, written out member by member).
// 0x000000014065E150
Record_14065E150* sub_000000014065E150(Record_14065E150* pThis, Record_14065E150* pRight)
{
    DroppedBuffer_14065E150(3);
    pThis->tName = static_cast<Text_14065E150<0x218>&&>(pRight->tName);
    pThis->n218 = pRight->n218;
    pThis->tFirst = static_cast<Text_14065E150<0x28>&&>(pRight->tFirst);
    pThis->n248 = pRight->n248;
    pThis->tSecond = static_cast<Text_14065E150<0x28>&&>(pRight->tSecond);
    pThis->n278 = pRight->n278;
    pThis->t27C = pRight->t27C;
    pThis->n290 = pRight->n290;
    pThis->b298 = pRight->b298;
    pThis->tOptional2A0 = static_cast<Optional_14065E150<long long>&&>(pRight->tOptional2A0);
    pThis->tOptional2B0 = static_cast<Optional_14065E150<long long>&&>(pRight->tOptional2B0);
    pThis->tOptional2C0 = static_cast<Optional_14065E150<long long>&&>(pRight->tOptional2C0);
    pThis->tOptional2D0 = static_cast<Optional_14065E150<long long>&&>(pRight->tOptional2D0);
    pThis->b2E0 = pRight->b2E0;
    return pThis;
}
