// iblis: std:c++17
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
// volatile: the original loads the pointer into a register and tests it instead of comparing memory with 0.
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620


struct sub_0000000141343C30_Info
{
    char pad00[0xA8];
    unsigned int nFlags;                    // 0xA8
    char padAC[0x1A0 - 0xAC];
    const char* pName;                      // 0x1A0
    unsigned long long nNameLength;         // 0x1A8
};



void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0

struct sub_0000000141343C30_String
{
    char pData[32];
    sub_0000000141343C30_String(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(this, pText, nLength);
    }
    ~sub_0000000141343C30_String();
};

struct sub_0000000141343C30_Owner
{
    void* pUnk00;
    sub_0000000141343C30_Info* pInfo;       // 0x08

    sub_0000000141343C30_String GetName();
};

// Returns a copy of the owner's name; checks the calling thread first when the info asks for it.
// 0x0000000141343C30
sub_0000000141343C30_String sub_0000000141343C30_Owner::GetName()
{
    sub_0000000141343C30_Info* pInfo = this->pInfo;
    if (pInfo && (bool)((pInfo->nFlags >> 4) & 1) && g_0000000141EBD620)
    {
        GetCurrentThreadId();
    }
    return sub_0000000141343C30_String(this->pInfo->pName, this->pInfo->nNameLength);
}
