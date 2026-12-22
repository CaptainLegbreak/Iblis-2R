// 0x0000000141343C30  returns a copy of the name kept in the owner's settings

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// volatile: the original loads the pointer into a register and tests it instead of comparing memory with 0.
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620

struct Name_141343C30
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_141343C30
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    char pad10[0x18];

    ~String_141343C30();
    String_141343C30(const Name_141343C30& tName) { sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), tName.pData, tName.nSize); }
};
struct Settings_141343C30
{
    char pad00[0xA8];
    unsigned int nFlags;                    // 0xA8
    char padAC[0x1A0 - 0xAC];
    Name_141343C30 tName;                   // 0x1A0
};
struct Owner_141343C30
{
    char pad000[8];
    Settings_141343C30* pSettings;          // 0x08

    String_141343C30 GetName();
};

// 0x0000000141343C30
String_141343C30 Owner_141343C30::GetName()
{
    Settings_141343C30* pSettings = this->pSettings;
    if (pSettings && (bool)((pSettings->nFlags >> 4) & 1) && g_0000000141EBD620)
        GetCurrentThreadId();
    return String_141343C30(this->pSettings->tName);
}
