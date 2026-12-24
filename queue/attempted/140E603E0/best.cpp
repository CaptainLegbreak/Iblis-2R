// Copies a 0x90-byte message onto the stack and signals the owner's event.
typedef void* HANDLE;
extern "C" __declspec(dllimport) int __stdcall SetEvent(HANDLE hEvent);

struct Message_140E603E0
{
    unsigned long long nData[18];           // 0x00
};

struct Owner_140E603E0
{
    char unk0x00[0x80];
    HANDLE hEvent;                          // 0x80
};

// 0x0000000140E603E0
void sub_0000000140E603E0(Owner_140E603E0* pOwner, const Message_140E603E0* pMessage)
{
    Message_140E603E0 tMessage = *pMessage;
    SetEvent(pOwner->hEvent);
}
