// Constructor: clears the pointer at +0x00, constructs the critical section at +0x08 (0x140A3F220) and an
// auto-reset event, not signalled, at +0x38 (0x140A74370). Written from the disassembly as a plain function.

struct sub_000000014004A8D0_Object;
struct sub_0000000140A74370_Event;

struct sub_0000000140B698F0_Object
{
    void* pData;                                     // +0x00
    unsigned char aCriticalSection[0x30];            // +0x08
    unsigned char aEvent[0x8];                       // +0x38
};

void sub_0000000140A3F220(sub_000000014004A8D0_Object* pObject);   // 0x0000000140A3F220
sub_0000000140A74370_Event* sub_0000000140A74370(sub_0000000140A74370_Event* pEvent, bool bInitialState);   // 0x0000000140A74370

// 0x0000000140B698F0
sub_0000000140B698F0_Object* sub_0000000140B698F0(sub_0000000140B698F0_Object* pObject)
{
    pObject->pData = nullptr;
    sub_0000000140A3F220(reinterpret_cast<sub_000000014004A8D0_Object*>(pObject->aCriticalSection));
    sub_0000000140A74370(reinterpret_cast<sub_0000000140A74370_Event*>(pObject->aEvent), false);
    return pObject;
}
