struct Target_14104EE80
{
    char pad00[0x10];
    void* pObject;              // 0x10
};

struct Request_14104EE80
{
    int nKind;                  // 0x00
    int aValues[3];             // 0x04
    Target_14104EE80* pTarget;  // 0x10
};

void sub_000000014061D0E0(void* pList, Target_14104EE80* pTarget);   // 0x000000014061D0E0
// iblis: differs the list at +8 and the target are only passed through here; their shared-reference types live in the other unit

class Handler_14104EE80
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual bool Accept(void* pTarget, int* pValues, int nKind);   // slot 0x38

    char aList[8];              // 0x08

};

// Passes the target's object to Accept when the request has a target and any non-zero value, and adds the target to the list at +8
// when it is accepted.
// 0x000000014104EE80
bool sub_000000014104EE80(Handler_14104EE80* pThis, Request_14104EE80* pRequest)
{
    if (pRequest->pTarget)
    {
        for (unsigned int i = 0; i < 3; ++i)
        {
            if (pRequest->aValues[i] != 0)
            {
                if (pThis->Accept(pRequest->pTarget->pObject, pRequest->aValues, pRequest->nKind))
                {
                    sub_000000014061D0E0(pThis->aList, pRequest->pTarget);
                    return true;
                }
                return false;
            }
        }
    }
    return false;
}
