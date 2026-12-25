// Records the code of the text and adds 2 when the "rotw-dlc" feature is on.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_1400357E0(const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
    ~String_1400357E0()
    {
        if (!bLocal)
        {
            char* pText = pData;
            sub_0000000140B3AC60()->Free(pText);
        }
    }
};
int sub_0000000140B4AB70(const char** ppText);   // 0x0000000140B4AB70
bool sub_0000000140B88AA0(const String_1400357E0* pName, bool bFlag);   // 0x0000000140B88AA0
extern unsigned long long g_0000000141C814A8;   // 0x0000000141C814A8

// 0x0000000140621370
void sub_0000000140621370(void* pUnused, const char** ppText)
{
    int nCode = sub_0000000140B4AB70(ppText);
    g_0000000141C814A8 = (unsigned int)nCode;
    if (nCode)
    {
        bool bEnabled = sub_0000000140B88AA0(&String_1400357E0("rotw-dlc", 8), true);
        g_0000000141C814A8 += bEnabled ? 2 : 0;
    }
}
