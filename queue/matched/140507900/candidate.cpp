struct HandleArray_140510160;
void sub_0000000140510160(HandleArray_140510160* pArray);   // 0x0000000140510160
struct Array_1405101F0;
void sub_00000001405101F0(Array_1405101F0* pThis, Array_1405101F0* pOther);   // 0x00000001405101F0

extern const void* const g_0000000141576E20;   // 0x0000000141576E20

// A key whose moved-from state is the shared empty value.
struct Key_140507900
{
    const void* p;
    Key_140507900(Key_140507900&& other) : p(other.p) { other.p = g_0000000141576E20; }
    Key_140507900& operator=(Key_140507900&& other)
    {
        if (this != &other) {
            p = other.p;
            other.p = g_0000000141576E20;
        }
        return *this;
    }
    ~Key_140507900() { p = g_0000000141576E20; }
};

// A handle array with room for one handle inside it; the capacity's top bit marks storage it does not own.
struct Handles_140507900
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bInline : 1;
    char aInline[0x10];                     // 0x18

    Handles_140507900(Handles_140507900&& other) : nSize(0)
    {
        pData = aInline; nCapacity = 1; bInline = 1;
        sub_00000001405101F0(reinterpret_cast<Array_1405101F0*>(this), reinterpret_cast<Array_1405101F0*>(&other));
    }
    Handles_140507900& operator=(Handles_140507900&& other)
    {
        if (this != &other) {
            sub_0000000140510160(reinterpret_cast<HandleArray_140510160*>(this));
            sub_00000001405101F0(reinterpret_cast<Array_1405101F0*>(this), reinterpret_cast<Array_1405101F0*>(&other));
        }
        return *this;
    }
    ~Handles_140507900() { sub_0000000140510160(reinterpret_cast<HandleArray_140510160*>(this)); }
};

struct Entry_140507900
{
    Key_140507900 tKey;                     // 0x00
    Handles_140507900 tHandles;             // 0x08
};

struct Owner_140507900
{
    char pad0[0x38];
    Entry_140507900* pBegin;                // 0x38
    Entry_140507900* pEnd;                  // 0x40

    void sub_0000000140507900(unsigned long long nIndex);
};

// Removes the entry at nIndex by moving the last entry into its place.
// 0x0000000140507900
void Owner_140507900::sub_0000000140507900(unsigned long long nIndex)
{
    Entry_140507900 tLast(static_cast<Entry_140507900&&>(pEnd[-1]));
    pBegin[nIndex] = static_cast<Entry_140507900&&>(tLast);
    
    pEnd[-1].~Entry_140507900();
    pEnd = pEnd - 1;
}
