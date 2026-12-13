// Hands an item to the sink while holding the object's lock, and returns it.
struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

class Sink_1414ED620
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Push(void* pItem);
};

struct Locked_1414ED620
{
    char aPad0[0x28];
    CRITICAL_SECTION tLock;
    char aPad50[0x50];
    Sink_1414ED620* pSink;
};

// 0x00000001414ED620
void* sub_00000001414ED620(Locked_1414ED620* pObject, void* pItem)
{
    EnterCriticalSection(&pObject->tLock);
    pObject->pSink->Push(pItem);
    LeaveCriticalSection(&pObject->tLock);
    return pItem;
}
