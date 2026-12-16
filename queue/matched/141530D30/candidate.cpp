// Resets both name strings and the flag, refreshes three parts from the source, then returns a copy of the first name.
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

class String_0000000141530D30
{
public:
    String_0000000141530D30* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct Object_0000000141530D30;

void sub_0000000140BC12E0(void* pMember, const void* pOther);   // 0x0000000140BC12E0
// iblis: differs here it copies the string at rdx into rcx; the one-argument units never pass rdx
void sub_0000000141531790(Object_0000000141530D30* pThis, void* pSource);   // 0x0000000141531790
void sub_0000000141530DC0(Object_0000000141530D30* pThis, void* pSource);   // 0x0000000141530DC0
void sub_00000001415318F0(Object_0000000141530D30* pThis, void* pSource);   // 0x00000001415318F0

struct Object_0000000141530D30
{
    char aHeader[0x20];                 // 0x00
    String_0000000141530D30 tFirst;     // 0x20
    String_0000000141530D30 tSecond;    // 0x40
    char aPad[8];                       // 0x60
    bool bFlag;                         // 0x68
};

// 0x0000000141530D30
String_0000000141530D30* sub_0000000141530D30(Object_0000000141530D30* pThis, String_0000000141530D30* pResult, void* pSource)
{
    pThis->tFirst.Assign(g_00000001415F6C40, 0);
    pThis->bFlag = false;
    pThis->tSecond.Assign(g_00000001415F6C40, 0);
    sub_0000000141531790(pThis, pSource);
    sub_0000000141530DC0(pThis, pSource);
    sub_00000001415318F0(pThis, pSource);
    sub_0000000140BC12E0(pResult, &pThis->tFirst);
    return pResult;
}
