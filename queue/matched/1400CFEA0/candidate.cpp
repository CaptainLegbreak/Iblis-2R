extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();
struct Object_00000001400CFEA0 { char pad0[0x138]; long long nNextTick; };
void sub_00000001400CCD60(Object_00000001400CFEA0* pObject, int nFlags);   // 0x00000001400CCD60

// 0x00000001400CFEA0
bool sub_00000001400CFEA0(Object_00000001400CFEA0* pObject)
{
    if ((long long)GetTickCount64() > pObject->nNextTick)
    {
        sub_00000001400CCD60(pObject, 0);
        pObject->nNextTick = GetTickCount64() + 500;
    }
    return true;
}
