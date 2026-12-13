extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct TaggedSlot140405C70 { void* pTagged; unsigned char aStorage[0x20]; };
void sub_0000000140405C70(TaggedSlot140405C70* pSlot);   // 0x0000000140405C70

struct Request_140BCE970;

struct IListener_140BCE970
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void OnClosed(Request_140BCE970* pRequest);
};

struct Request_140BCE970
{
    char pad000[0x620];
    TaggedSlot140405C70 tCallback;      // 0x620
    IListener_140BCE970* pListener;     // 0x648
    bool bClosed;                       // 0x650
    void* hFile;                        // 0x658
    void* hEvent;                       // 0x660
};

// Closes the request's handles and marks it closed; when asked, drops its callback and tells the listener.
// 0x0000000140BCE970
void sub_0000000140BCE970(Request_140BCE970* pRequest, bool bNotify)
{
    if (pRequest->hFile != (void*)-1)
        CloseHandle(pRequest->hFile);
    if (pRequest->hEvent)
        CloseHandle(pRequest->hEvent);
    pRequest->bClosed = true;
    if (bNotify)
    {
        IListener_140BCE970* pListener = pRequest->pListener;
        sub_0000000140405C70(&pRequest->tCallback);
        pListener->OnClosed(pRequest);
    }
}
