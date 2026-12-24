struct TextView_14147A1B0
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};

struct Window_14147A1B0
{
    void* pHandle;                  // 0x00
    unsigned char aUnknown08[0x18];
    unsigned char tTitle[0x20];     // 0x20
    unsigned char aUnknown40[0x148];
    bool bPending;                  // 0x188
};

struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
int sub_0000000140B04400(void* pObject, int nValue, ...);   // 0x0000000140B04400
int sub_000000014144F570();   // 0x000000014144F570

// Stores the new title and sends it on; when that succeeds, flushes the pending refresh.
// 0x000000014147A1B0
void sub_000000014147A1B0(Window_14147A1B0* pThis, const TextView_14147A1B0* pTitle)
{
    ((String_1400357E0*)(pThis->tTitle))->assign(pTitle->pText, pTitle->nLength);
    if (sub_0000000140B04400(pThis->pHandle, 0x2712, pTitle->pText))
    {
        if (pThis->bPending)
        {
            if (sub_000000014144F570())
                sub_000000014144F570();
            pThis->bPending = false;
        }
        if (sub_000000014144F570())
            sub_000000014144F570();
    }
}
