extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();
struct Object_00000001400E7530 { char pad0[0x138]; long long nNextTick; };
void sub_00000001400E4370(Object_00000001400E7530* pObject, int nFlags);   // 0x00000001400E4370

// 0x00000001400E7530
bool sub_00000001400E7530(Object_00000001400E7530* pObject)
{
    if ((long long)GetTickCount64() > pObject->nNextTick)
    {
        sub_00000001400E4370(pObject, 0);
        pObject->nNextTick = GetTickCount64() + 500;
    }
    return true;
}
