struct HandleArray_14057EB70;
void sub_000000014057EB70(HandleArray_14057EB70* pArray);   // 0x000000014057EB70
struct Array_14057EC00;
void sub_000000014057EC00(Array_14057EC00* pThis, Array_14057EC00* pOther);   // 0x000000014057EC00

extern const void* const g_0000000141658BC0;   // 0x0000000141658BC0

// A key whose moved-from state is the shared empty value.
struct Key_140576410
{
    const void* p;
    Key_140576410(Key_140576410&& other) : p(other.p) { other.p = g_0000000141658BC0; }
    Key_140576410& operator=(Key_140576410&& other)
    {
        if (this != &other) {
            p = other.p;
            other.p = g_0000000141658BC0;
        }
        return *this;
    }
    ~Key_140576410() { p = g_0000000141658BC0; }
};

// A handle array with room for one handle inside it; the capacity's top bit marks storage it does not own.
struct Handles_140576410
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[0x10];                     // 0x18

    Handles_140576410(Handles_140576410&& other) : pData(aInline), nSize(0), nCapacity(0x8000000000000001ull)
    {
        sub_000000014057EC00(reinterpret_cast<Array_14057EC00*>(this), reinterpret_cast<Array_14057EC00*>(&other));
    }
    Handles_140576410& operator=(Handles_140576410&& other)
    {
        if (this != &other) {
            sub_000000014057EB70(reinterpret_cast<HandleArray_14057EB70*>(this));
            sub_000000014057EC00(reinterpret_cast<Array_14057EC00*>(this), reinterpret_cast<Array_14057EC00*>(&other));
        }
        return *this;
    }
    ~Handles_140576410() { sub_000000014057EB70(reinterpret_cast<HandleArray_14057EB70*>(this)); }
};

struct Entry_140576410
{
    Key_140576410 tKey;                     // 0x00
    Handles_140576410 tHandles;             // 0x08
};

struct Owner_140576410
{
    char pad0[0x38];
    Entry_140576410* pBegin;                // 0x38
    Entry_140576410* pEnd;                  // 0x40

    void sub_0000000140576410(unsigned long long nFirst, unsigned long long nSecond);
};

// Swaps the entries at nFirst and nSecond.
// 0x0000000140576410
void Owner_140576410::sub_0000000140576410(unsigned long long nFirst, unsigned long long nSecond)
{
    Entry_140576410& tFirst = pBegin[nFirst];
    Entry_140576410& tSecond = pBegin[nSecond];
    Entry_140576410 tTemp(static_cast<Entry_140576410&&>(tFirst));
    tFirst = static_cast<Entry_140576410&&>(tSecond);
    tSecond = static_cast<Entry_140576410&&>(tTemp);
}
