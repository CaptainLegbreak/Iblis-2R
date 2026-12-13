// 0x0000000140DD2780  lane 2r-djd1
// Shuts down the worker at +0x328: stops the part at +0x1C0 first (returning its error), then deletes the worker's
// critical section, closes its handle and gives the worker back. An invalid worker (-1) reports error 0x25.
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* pCriticalSection);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct Settings_0000000140D5E9C0 { char pad0[0x1C]; int nValue; };
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };
extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658

struct sub_0000000140DB38F0_Object;
void sub_0000000140D81ED0(void* pQueue, sub_0000000140DB38F0_Object* pObject);   // 0x0000000140D81ED0

struct Worker_140DD2780
{
    void* hThread;                              // 0x00
    char pad08[0x10];
    char aCriticalSection[0x28];                // 0x18
};

int sub_0000000140DAB500(void* pPart);   // 0x0000000140DAB500

struct Owner_140DD2780
{
    char pad000[0x1C0];
    char aPart[0x168];                          // 0x1C0
    Worker_140DD2780* pWorker;                  // 0x328
};

// 0x0000000140DD2780
int sub_0000000140DD2780(Owner_140DD2780* pOwner)
{
    int nResult = sub_0000000140DAB500(pOwner->aPart);
    if (!nResult)
    {
        Worker_140DD2780* pWorker = pOwner->pWorker;
        if (pWorker)
        {
            if (pWorker != reinterpret_cast<Worker_140DD2780*>(-1))
            {
                DeleteCriticalSection(pWorker->aCriticalSection);
                if (pWorker->hThread)
                    CloseHandle(pWorker->hThread);
                sub_0000000140D81ED0(g_0000000141998658->pSettings, reinterpret_cast<sub_0000000140DB38F0_Object*>(pWorker));
            }
            else
                return 0x25;
        }
        nResult = 0;
    }
    return nResult;
}
