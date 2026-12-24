// 0x000000014145F8E0  sets a value when unset, then runs a step twice when the first succeeds

struct sub_000000014145F8E0_State
{
    char pad00[0x3D0];
    long long nValue;   // 0x3D0
};

struct sub_000000014145F8E0_Object
{
    void* pUnused00;                        // 0x00
    sub_000000014145F8E0_State* pState;     // 0x08
};

int sub_000000014144F570(sub_000000014145F8E0_Object* pObject);   // 0x000000014144F570

// 0x000000014145F8E0
void sub_000000014145F8E0(sub_000000014145F8E0_Object* pObject, long long nValue)
{
    if (pObject->pState->nValue <= 0)
    {
        pObject->pState->nValue = nValue;
        if (sub_000000014144F570(pObject))
            sub_000000014144F570(pObject);
    }
}
