// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// A string with sixteen characters of its own; the top bit of the capacity marks that they are in use.
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_14007A040() { nSize = 0; pData = aBuffer; nCapacity = 15; bLocal = 1; pData[0] = 0; }
    String_14007A040(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), pText, nLength); }
    ~String_14007A040()
    {
        if (!bLocal)
        {
            char* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

struct Uuid_141478BA0;
String_14007A040 sub_0000000141478BA0(const Uuid_141478BA0* pUuid);   // 0x0000000141478BA0
// iblis: differs returns the string by value, as this caller uses it
unsigned int sub_0000000141478AE0();   // 0x0000000141478AE0

struct UuidParts_14147F570
{
    unsigned int n00, n04, n08, n0C;

    UuidParts_14147F570(unsigned int n0, unsigned int n1, unsigned int n2, unsigned int n3) : n00(n0), n04(n1), n08(n2), n0C(n3) {}
    static UuidParts_14147F570 Random()
    {
        return UuidParts_14147F570(sub_0000000141478AE0(), sub_0000000141478AE0(), sub_0000000141478AE0(), sub_0000000141478AE0());
    }
};

// Where the telemetry keeps its settings.
struct ISettings_14147F570
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool Write(const String_14007A040& tName, const String_14007A040& tValue);
    virtual bool Read(const String_14007A040& tName, String_14007A040& tValue);
};

struct Telemetry_14147F570
{
    String_14007A040 GetInstallationId(ISettings_14147F570* pSettings);
};

// The identifier of this installation: the stored one, or a new random one when it can be stored; otherwise empty.
// 0x000000014147F570
String_14007A040 Telemetry_14147F570::GetInstallationId(ISettings_14147F570* pSettings)
{
    String_14007A040 tId;
    if (pSettings && !pSettings->Read(String_14007A040("InstallationId", 14), tId))
    {
        const UuidParts_14147F570 tUuid = UuidParts_14147F570::Random();
        {
            String_14007A040 tText = sub_0000000141478BA0(reinterpret_cast<const Uuid_141478BA0*>(&tUuid));
            tId.MoveFrom(tText);
        }
        if (!pSettings->Write(String_14007A040("InstallationId", 14), tId))
            tId.Clear();
    }
    return tId;
}
