// 0x00000001412BD190  returns a copy of the name kept in the owner's settings

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// volatile: the original loads the pointer into a register and tests it instead of comparing memory with 0.
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268

struct Name_1412BD190
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1412BD190
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    char pad10[0x18];

    ~String_1412BD190();
    String_1412BD190(const Name_1412BD190& tName) { sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), tName.pData, tName.nSize); }
};
struct Settings_1412BD190
{
    char pad00[0xA8];
    unsigned int nFlags;                    // 0xA8
    char padAC[0x1A0 - 0xAC];
    Name_1412BD190 tName;                   // 0x1A0
};
struct Owner_1412BD190
{
    char pad000[8];
    Settings_1412BD190* pSettings;          // 0x08

    String_1412BD190 GetName();
};

// 0x00000001412BD190
String_1412BD190 Owner_1412BD190::GetName()
{
    Settings_1412BD190* pSettings = this->pSettings;
    if (pSettings && (bool)((pSettings->nFlags >> 4) & 1) && g_0000000141DCE268)
        GetCurrentThreadId();
    return String_1412BD190(this->pSettings->tName);
}
