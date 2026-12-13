inline void* operator new(unsigned long long, void* p) { return p; }
template <int N>
struct InlineString_1406061C0
{
    char* pData;
    long long nSize;
    unsigned long long nCapacity;   // top bit: the buffer is inline
    char aBuffer[N];

    InlineString_1406061C0()
    {
        pData = aBuffer;
        nSize = 0;
        aBuffer[0] = 0;
        nCapacity = 0x8000000000000000ull | N;
    }
};

struct Object_1406061C0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    InlineString_1406061C0<0x9A> tFirst;    // 0x18
    InlineString_1406061C0<0x2F> tSecond;   // 0xD0
    void* p118;                             // 0x118

    Object_1406061C0* Construct();
};

// Constructor: zeroes the pointers and sets up two empty inline strings.
// 0x00000001406061C0
Object_1406061C0* sub_00000001406061C0(Object_1406061C0* pObject)
{
    pObject->p00 = nullptr;
    pObject->p08 = nullptr;
    pObject->p10 = nullptr;
    new (&pObject->tFirst) InlineString_1406061C0<0x9A>();
    new (&pObject->tSecond) InlineString_1406061C0<0x2F>();
    pObject->p118 = nullptr;
    return pObject;
}
