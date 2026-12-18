// 0x000000014014A900  Source/D2Client/Game/ControllerManager.cpp
// D2R-only (controller targeting): whether an id is set (not -1) and 0x1403377D0 does not reject it. A member:
// the object in rcx is not used.

bool sub_00000001403377D0(int nId);   // 0x00000001403377D0

// 0x000000014014A900
bool sub_000000014014A900(void* pUnused, int nId)
{
    return nId != -1 && !sub_00000001403377D0(nId);
}
