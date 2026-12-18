// 0x000000014014A930  Source/D2Client/Game/ControllerManager.cpp
// D2R-only (controller targeting): whether an id is set (not -1) and 0x140117BD0 finds it (any third key). A member:
// the object in rcx is not used.

int sub_0000000140117BD0(unsigned char nType, int nId, int nKey);   // 0x0000000140117BD0

// 0x000000014014A930
bool sub_000000014014A930(void* pUnused, unsigned char nType, int nId)
{
    return nId != -1 && sub_0000000140117BD0(nType, nId, -1) != -1;
}
