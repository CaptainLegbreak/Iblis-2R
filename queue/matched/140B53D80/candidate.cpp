extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct TaggedSlot14007E4D0 { void* pTagged; unsigned char aStorage[0x20]; };
void sub_000000014007E4D0(TaggedSlot14007E4D0* pSlot);   // 0x000000014007E4D0

struct Request_140B53D80;

struct IListener_140B53D80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void OnClosed(Request_140B53D80* pRequest);
};

struct Request_140B53D80
{
    char pad000[0x620];
    TaggedSlot14007E4D0 tCallback;      // 0x620
    IListener_140B53D80* pListener;     // 0x648
    bool bClosed;                       // 0x650
    void* hFile;                        // 0x658
    void* hEvent;                       // 0x660
};

// Closes the request's handles and marks it closed; when asked, drops its callback and tells the listener.
// 0x0000000140B53D80
void sub_0000000140B53D80(Request_140B53D80* pRequest, bool bNotify)
{
    if (pRequest->hFile != (void*)-1)
        CloseHandle(pRequest->hFile);
    if (pRequest->hEvent)
        CloseHandle(pRequest->hEvent);
    pRequest->bClosed = true;
    if (bNotify)
    {
        IListener_140B53D80* pListener = pRequest->pListener;
        sub_000000014007E4D0(&pRequest->tCallback);
        pListener->OnClosed(pRequest);
    }
}
