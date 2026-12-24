// Resets both name strings and the flag, refreshes three parts from the source, then returns a copy of the first name.

class String_00000001414A26F0
{
public:
    String_00000001414A26F0* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct Object_00000001414A26F0;

void sub_0000000140B46FA0(void* pMember, const void* pOther);   // 0x0000000140B46FA0
// iblis: differs here it copies the string at rdx into rcx; the one-argument units never pass rdx
void sub_00000001414A3150(Object_00000001414A26F0* pThis, void* pSource);   // 0x00000001414A3150
void sub_00000001414A2780(Object_00000001414A26F0* pThis, void* pSource);   // 0x00000001414A2780
void sub_00000001414A32B0(Object_00000001414A26F0* pThis, void* pSource);   // 0x00000001414A32B0

struct Object_00000001414A26F0
{
    char aHeader[0x20];                 // 0x00
    String_00000001414A26F0 tFirst;     // 0x20
    String_00000001414A26F0 tSecond;    // 0x40
    char aPad[8];                       // 0x60
    bool bFlag;                         // 0x68
};

// 0x00000001414A26F0
String_00000001414A26F0* sub_00000001414A26F0(Object_00000001414A26F0* pThis, String_00000001414A26F0* pResult, void* pSource)
{
    pThis->tFirst.Assign("", 0);
    pThis->bFlag = false;
    pThis->tSecond.Assign("", 0);
    sub_00000001414A3150(pThis, pSource);
    sub_00000001414A2780(pThis, pSource);
    sub_00000001414A32B0(pThis, pSource);
    sub_0000000140B46FA0(pResult, &pThis->tFirst);
    return pResult;
}
