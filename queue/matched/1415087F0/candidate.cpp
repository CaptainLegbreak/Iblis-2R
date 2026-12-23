struct TextView_1415087F0
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};

struct Window_1415087F0
{
    void* pHandle;                  // 0x00
    unsigned char aUnknown08[0x18];
    unsigned char tTitle[0x20];     // 0x20
    unsigned char aUnknown40[0x148];
    bool bPending;                  // 0x188
};

struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
int sub_0000000140B7E370(void* pObject, int nValue, ...);   // 0x0000000140B7E370
int sub_00000001414DDBA0();   // 0x00000001414DDBA0

// Stores the new title and sends it on; when that succeeds, flushes the pending refresh.
// 0x00000001415087F0
void sub_00000001415087F0(Window_1415087F0* pThis, const TextView_1415087F0* pTitle)
{
    ((String_140035890*)(pThis->tTitle))->assign(pTitle->pText, pTitle->nLength);
    if (sub_0000000140B7E370(pThis->pHandle, 0x2712, pTitle->pText))
    {
        if (pThis->bPending)
        {
            if (sub_00000001414DDBA0())
                sub_00000001414DDBA0();
            pThis->bPending = false;
        }
        if (sub_00000001414DDBA0())
            sub_00000001414DDBA0();
    }
}
