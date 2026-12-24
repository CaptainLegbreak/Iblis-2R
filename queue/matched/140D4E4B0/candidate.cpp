// 0x0000000140D4E4B0  lane 2r-djd1
// Shuts down the worker at +0x328: stops the part at +0x1C0 first (returning its error), then deletes the worker's
// critical section, closes its handle and gives the worker back. An invalid worker (-1) reports error 0x25.
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* pCriticalSection);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct Settings_0000000140CDA760 { char pad0[0x1C]; int nValue; };
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };
extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8

struct sub_0000000140D2F620_Object;
void sub_0000000140CFDC00(void* pQueue, sub_0000000140D2F620_Object* pObject);   // 0x0000000140CFDC00

struct Worker_140D4E4B0
{
    void* hThread;                              // 0x00
    char pad08[0x10];
    char aCriticalSection[0x28];                // 0x18
};

int sub_0000000140D27230(void* pPart);   // 0x0000000140D27230

struct Owner_140D4E4B0
{
    char pad000[0x1C0];
    char aPart[0x168];                          // 0x1C0
    Worker_140D4E4B0* pWorker;                  // 0x328
};

// 0x0000000140D4E4B0
int sub_0000000140D4E4B0(Owner_140D4E4B0* pOwner)
{
    int nResult = sub_0000000140D27230(pOwner->aPart);
    if (!nResult)
    {
        Worker_140D4E4B0* pWorker = pOwner->pWorker;
        if (pWorker)
        {
            if (pWorker != reinterpret_cast<Worker_140D4E4B0*>(-1))
            {
                DeleteCriticalSection(pWorker->aCriticalSection);
                if (pWorker->hThread)
                    CloseHandle(pWorker->hThread);
                sub_0000000140CFDC00(g_00000001418A95B8->pSettings, reinterpret_cast<sub_0000000140D2F620_Object*>(pWorker));
            }
            else
                return 0x25;
        }
        nResult = 0;
    }
    return nResult;
}
