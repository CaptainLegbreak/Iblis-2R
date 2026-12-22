struct HandleArray_14057EB70;
void sub_000000014057EB70(HandleArray_14057EB70* pArray);   // 0x000000014057EB70
struct Array_14057EC00;
void sub_000000014057EC00(Array_14057EC00* pThis, Array_14057EC00* pOther);   // 0x000000014057EC00

extern const void* const g_0000000141658BC0;   // 0x0000000141658BC0

// A key whose moved-from state is the shared empty value.
struct Key_140576310
{
    const void* p;
    Key_140576310(Key_140576310&& other) : p(other.p) { other.p = g_0000000141658BC0; }
    Key_140576310& operator=(Key_140576310&& other)
    {
        if (this != &other) {
            p = other.p;
            other.p = g_0000000141658BC0;
        }
        return *this;
    }
    ~Key_140576310() { p = g_0000000141658BC0; }
};

// A handle array with room for one handle inside it; the capacity's top bit marks storage it does not own.
struct Handles_140576310
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bInline : 1;
    char aInline[0x10];                     // 0x18

    Handles_140576310(Handles_140576310&& other) : nSize(0)
    {
        pData = aInline; nCapacity = 1; bInline = 1;
        sub_000000014057EC00(reinterpret_cast<Array_14057EC00*>(this), reinterpret_cast<Array_14057EC00*>(&other));
    }
    Handles_140576310& operator=(Handles_140576310&& other)
    {
        if (this != &other) {
            sub_000000014057EB70(reinterpret_cast<HandleArray_14057EB70*>(this));
            sub_000000014057EC00(reinterpret_cast<Array_14057EC00*>(this), reinterpret_cast<Array_14057EC00*>(&other));
        }
        return *this;
    }
    ~Handles_140576310() { sub_000000014057EB70(reinterpret_cast<HandleArray_14057EB70*>(this)); }
};

struct Entry_140576310
{
    Key_140576310 tKey;                     // 0x00
    Handles_140576310 tHandles;             // 0x08
};

struct Owner_140576310
{
    char pad0[0x38];
    Entry_140576310* pBegin;                // 0x38
    Entry_140576310* pEnd;                  // 0x40

    void sub_0000000140576310(unsigned long long nIndex);
};

// Removes the entry at nIndex by moving the last entry into its place.
// 0x0000000140576310
void Owner_140576310::sub_0000000140576310(unsigned long long nIndex)
{
    Entry_140576310 tLast(static_cast<Entry_140576310&&>(pEnd[-1]));
    pBegin[nIndex] = static_cast<Entry_140576310&&>(tLast);
    
    pEnd[-1].~Entry_140576310();
    pEnd = pEnd - 1;
}
