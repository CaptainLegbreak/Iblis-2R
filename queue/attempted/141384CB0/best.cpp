void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct StringView_141384CB0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct String_141384CB0
{
    String_141384CB0(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    String_141384CB0(const StringView_141384CB0& tView) { sub_000000014005CDA0(this, tView.pData, tView.nSize); }

    void* pData;                            // 0x00
    char aRest[0x20];                       // 0x08
};

struct Profile_141384CB0
{
    char pad00[0x60];                       // 0x00
    StringView_141384CB0 tName;             // 0x60

    String_141384CB0 GetName() const { return String_141384CB0(tName); }
};

struct Session_141384CB0
{
    char pad00[0x258];                      // 0x00
    Profile_141384CB0* pProfile;            // 0x258
};

class Client_141384CB0
{
public:
    String_141384CB0 GetProfileName() const;

    void* pUnused00;                        // 0x00
    Session_141384CB0* pSession;            // 0x08
};

// 0x0000000141384CB0
String_141384CB0 Client_141384CB0::GetProfileName() const
{
    Profile_141384CB0* pProfile = pSession->pProfile;
    if (pProfile)
        return pProfile->GetName();

    return String_141384CB0(g_00000001415F6C40, 0);
}
