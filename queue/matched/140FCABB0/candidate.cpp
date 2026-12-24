struct Target_140FCABB0
{
    char pad00[0x10];
    void* pObject;              // 0x10
};

struct Request_140FCABB0
{
    int nKind;                  // 0x00
    int aValues[3];             // 0x04
    Target_140FCABB0* pTarget;  // 0x10
};

void sub_00000001405AD780(void* pList, Target_140FCABB0* pTarget);   // 0x00000001405AD780
// iblis: differs the list at +8 and the target are only passed through here; their shared-reference types live in the other unit

class Handler_140FCABB0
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
// 0x0000000140FCABB0
bool sub_0000000140FCABB0(Handler_140FCABB0* pThis, Request_140FCABB0* pRequest)
{
    if (pRequest->pTarget)
    {
        for (unsigned int i = 0; i < 3; ++i)
        {
            if (pRequest->aValues[i] != 0)
            {
                if (pThis->Accept(pRequest->pTarget->pObject, pRequest->aValues, pRequest->nKind))
                {
                    sub_00000001405AD780(pThis->aList, pRequest->pTarget);
                    return true;
                }
                return false;
            }
        }
    }
    return false;
}
