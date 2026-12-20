#include <cstring>

void sub_00000001407C3A90(void* pMemory, unsigned long long nBytes);   // 0x00000001407C3A90

// The engine's small-buffer string (as 0x1407C3580 has it): the text lives in aBuffer up to 15 characters, else
// aBuffer holds the heap pointer.
class String_00000001407C3580
{
public:
    String_00000001407C3580() : nSize(0), nCapacity(15) { aBuffer[0] = 0; }
    String_00000001407C3580(const char* szText) : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, strlen(szText));
    }
    String_00000001407C3580(String_00000001407C3580&& other)
    {
        memcpy(this, &other, sizeof(*this));
        other.nSize = 0;
        other.nCapacity = 15;
        other.aBuffer[0] = 0;
    }
    ~String_00000001407C3580()
    {
        if (nCapacity >= 16)
            sub_00000001407C3A90(*(char**)aBuffer, nCapacity + 1);
        nSize = 0;
        nCapacity = 15;
        aBuffer[0] = 0;
    }
    String_00000001407C3580* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

// A name kept either in a heap string or in the inline buffer behind it.
struct Named_1407C22A0
{
    char aUnknown00[0x28];
    const char* szName;                     // 0x28
    char aName[1];                          // 0x30

    const char* GetName() const { return szName ? szName : aName; }
};

struct Owner_1407C22A0
{
    void* pUnknown00;                       // 0x00
    Named_1407C22A0* pNamed;                // 0x08

    String_00000001407C3580 GetName() const;
};

// 0x00000001407C22A0
String_00000001407C3580 Owner_1407C22A0::GetName() const
{
    return pNamed ? String_00000001407C3580(pNamed->GetName()) : String_00000001407C3580();
}
