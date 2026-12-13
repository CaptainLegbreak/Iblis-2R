// A constructor from a value: the base vtable, a member-wise copy of the value's fields (a word, a string,
// two members copied by their own copy functions), then the class vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern const char g_00000001417FEE30[];   // 0x00000001417FEE30

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
void sub_000000014013FF20(void* pTo, const void* pFrom);   // 0x000000014013FF20
void* sub_000000014008D6F0(void* pTo, const void* pFrom);   // 0x000000014008D6F0
// iblis: differs Payload_1413832F0's copy constructor, called directly on the member so no placement-new null check is made


struct String_14136C450
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char szBuffer[16];                      // 0x18
};

struct Value_14136C450
{
    unsigned long long nWord;               // 0x00
    String_14136C450 tName;                 // 0x08
    char tSecond[0x30];                     // 0x30
    char tThird[0x30];               // 0x60
};

struct Base_14136C450
{
    const void* pVtbl;

    Base_14136C450() { pVtbl = g_0000000141717548; }
};

struct Object_14136C450 : Base_14136C450
{
    unsigned long long nWord;               // 0x08
    String_14136C450 tName;                 // 0x10
    char tSecond[0x30];                     // 0x38
    char tThird[0x30];               // 0x68

    Object_14136C450* Construct(const Value_14136C450* pValue);
};

// 0x000000014136C450
Object_14136C450* Object_14136C450::Construct(const Value_14136C450* pValue)
{
    Object_14136C450* pThis = this;
    pThis->pVtbl = g_0000000141717548;
    pThis->nWord = pValue->nWord;
    sub_000000014005CDA0(&pThis->tName, pValue->tName.pData, pValue->tName.nSize);
    sub_000000014013FF20(pThis->tSecond, pValue->tSecond);
    sub_000000014008D6F0(pThis->tThird, pValue->tThird);
    pThis->pVtbl = g_00000001417FEE30;
    return pThis;
}
