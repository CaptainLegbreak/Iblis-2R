#include <cstring>

void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes);   // 0x0000000140752EC0

// The engine's small-buffer string (as 0x1407529B0 has it): the text lives in aBuffer up to 15 characters, else
// aBuffer holds the heap pointer.
class String_00000001407529B0
{
public:
    String_00000001407529B0() : nSize(0), nCapacity(15) { aBuffer[0] = 0; }
    String_00000001407529B0(const char* szText) : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, strlen(szText));
    }
    String_00000001407529B0(String_00000001407529B0&& other)
    {
        memcpy(this, &other, sizeof(*this));
        other.nSize = 0;
        other.nCapacity = 15;
        other.aBuffer[0] = 0;
    }
    ~String_00000001407529B0()
    {
        if (nCapacity >= 16)
            sub_0000000140752EC0(*(char**)aBuffer, nCapacity + 1);
        nSize = 0;
        nCapacity = 15;
        aBuffer[0] = 0;
    }
    String_00000001407529B0* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

// A name kept either in a heap string or in the inline buffer behind it.
struct Named_140751760
{
    char aUnknown00[0x28];
    const char* szName;                     // 0x28
    char aName[1];                          // 0x30

    const char* GetName() const { return szName ? szName : aName; }
};

struct Owner_140751760
{
    void* pUnknown00;                       // 0x00
    Named_140751760* pNamed;                // 0x08

    String_00000001407529B0 GetName() const;
};

// 0x0000000140751760
String_00000001407529B0 Owner_140751760::GetName() const
{
    return pNamed ? String_00000001407529B0(pNamed->GetName()) : String_00000001407529B0();
}
