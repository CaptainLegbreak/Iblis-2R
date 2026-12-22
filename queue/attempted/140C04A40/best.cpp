char* sub_0000000140C062C0();   // 0x0000000140C062C0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

extern void* g_0000000141E0F938;   // 0x0000000141E0F938

struct Session_140C04A40
{
    char pad000[0x120];
    bool bOpen;          // 0x120
    char pad121[7];
    bool bPending;       // 0x128
    bool bFlag129;       // 0x129
    bool bFlag12A;       // 0x12A
    char pad12B;
    int nCount;          // 0x12C
    bool bFlag130;       // 0x130
};

void sub_000000014008B440(Session_140C04A40* pSession);   // 0x000000014008B440
void* sub_0000000140C0FDC0(void* pClient);   // 0x0000000140C0FDC0
void sub_0000000140C42D80(void* pTarget, void* pMessage);   // 0x0000000140C42D80

// Ends the current session: unless one is pending, sends the closing message to the connected client first; then
// closes the session and clears its state.
// 0x0000000140C04A40
void sub_0000000140C04A40()
{
    Session_140C04A40* pSession = (Session_140C04A40*)(sub_0000000140C062C0() + 0x5162F0);
    if (pSession->bPending)
    {
        pSession->bPending = false;
        pSession->bFlag129 = false;
    }
    else
    {
        char* pManager = sub_0000000140C062C0();
        char* pClient = *(char**)(pManager + 0x50B4A8);
        if (pClient && *(int*)(pClient + 0x50819C) == 1)
        {
            void* pTarget = sub_0000000140C0FDC0(*(void**)(pManager + 0x50B4A8));
            void* pMessage = *(void**)(pManager + 0x50B4D0);
            if (!pMessage)
                pMessage = *(void**)((char*)g_0000000141E0F938 + 0x20);
            sub_0000000140C42D80(pTarget, pMessage);
        }
    }
    if (pSession->bOpen)
        sub_000000014008B440(pSession);
    pSession->bOpen = false;
    pSession->bFlag129 = false;
    pSession->bFlag12A = false;
    pSession->nCount = 0;
    pSession->bFlag130 = false;
    pSession->bPending = false;
}
