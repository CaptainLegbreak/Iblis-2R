// 0x00000001414EDF10  sets a value when unset, then runs a step twice when the first succeeds

struct sub_00000001414EDF10_State
{
    char pad00[0x3D0];
    long long nValue;   // 0x3D0
};

struct sub_00000001414EDF10_Object
{
    void* pUnused00;                        // 0x00
    sub_00000001414EDF10_State* pState;     // 0x08
};

int sub_00000001414DDBA0(sub_00000001414EDF10_Object* pObject);   // 0x00000001414DDBA0

// 0x00000001414EDF10
void sub_00000001414EDF10(sub_00000001414EDF10_Object* pObject, long long nValue)
{
    if (pObject->pState->nValue <= 0)
    {
        pObject->pState->nValue = nValue;
        if (sub_00000001414DDBA0(pObject))
            sub_00000001414DDBA0(pObject);
    }
}
