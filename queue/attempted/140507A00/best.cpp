struct HandleArray_140510160;
void sub_0000000140510160(HandleArray_140510160* pArray);   // 0x0000000140510160
struct Array_1405101F0;
void sub_00000001405101F0(Array_1405101F0* pThis, Array_1405101F0* pOther);   // 0x00000001405101F0

extern const void* const g_0000000141576E20;   // 0x0000000141576E20

// A key whose moved-from state is the shared empty value.
struct Key_140507A00
{
    const void* p;
    Key_140507A00(Key_140507A00&& other) : p(other.p) { other.p = g_0000000141576E20; }
    Key_140507A00& operator=(Key_140507A00&& other)
    {
        if (this != &other) {
            p = other.p;
            other.p = g_0000000141576E20;
        }
        return *this;
    }
    ~Key_140507A00() { p = g_0000000141576E20; }
};

// A handle array with room for one handle inside it; the capacity's top bit marks storage it does not own.
struct Handles_140507A00
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[0x10];                     // 0x18

    Handles_140507A00(Handles_140507A00&& other) : pData(aInline), nSize(0), nCapacity(0x8000000000000001ull)
    {
        sub_00000001405101F0(reinterpret_cast<Array_1405101F0*>(this), reinterpret_cast<Array_1405101F0*>(&other));
    }
    Handles_140507A00& operator=(Handles_140507A00&& other)
    {
        if (this != &other) {
            sub_0000000140510160(reinterpret_cast<HandleArray_140510160*>(this));
            sub_00000001405101F0(reinterpret_cast<Array_1405101F0*>(this), reinterpret_cast<Array_1405101F0*>(&other));
        }
        return *this;
    }
    ~Handles_140507A00() { sub_0000000140510160(reinterpret_cast<HandleArray_140510160*>(this)); }
};

struct Entry_140507A00
{
    Key_140507A00 tKey;                     // 0x00
    Handles_140507A00 tHandles;             // 0x08
};

struct Owner_140507A00
{
    char pad0[0x38];
    Entry_140507A00* pBegin;                // 0x38
    Entry_140507A00* pEnd;                  // 0x40

    void sub_0000000140507A00(unsigned long long nFirst, unsigned long long nSecond);
};

// Swaps the entries at nFirst and nSecond.
// 0x0000000140507A00
void Owner_140507A00::sub_0000000140507A00(unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_140507A00& tFirst = pBegin[nFirst];
    Entry_140507A00& tSecond = pBegin[nSecond];
    Entry_140507A00 tTemp(static_cast<Entry_140507A00&&>(tFirst));
    tFirst = static_cast<Entry_140507A00&&>(tSecond);
    tSecond = static_cast<Entry_140507A00&&>(tTemp);
}
