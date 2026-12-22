// Waits for the worker thread and closes its handle, then asks the manager's service to stop if it is running.
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct Manager;
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

class Service_1400672D0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual unsigned char IsRunning();   // +0x20
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void Stop();                 // +0x48
};

struct ServiceHost_1400672D0
{
    char _unk0x00[0x18];
    Service_1400672D0 service;          // +0x18
};

extern void* g_0000000141EFA860;   // 0x0000000141EFA860

// 0x00000001400672D0
bool sub_00000001400672D0()
{
    if (g_0000000141EFA860)
    {
        WaitForSingleObject(g_0000000141EFA860, 0xFFFFFFFF);
        CloseHandle(g_0000000141EFA860);
        g_0000000141EFA860 = nullptr;
    }
    ServiceHost_1400672D0* pHost = (ServiceHost_1400672D0*)((char*)((Manager*)sub_0000000140C062C0()) + 0x5085A0);
    if (pHost->service.IsRunning() & 1)
        pHost->service.Stop();
    return true;
}
