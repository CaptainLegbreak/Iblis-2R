// 0x000000014018B520  Source/D2Client/Game/TargetingController.cpp
// D2R-only (controller targeting): whether an id is a usable target (0x14014A900 on the controller manager) and the
// given filter accepts it. A member: the object in rcx is not used.

struct ControllerManager;

ControllerManager* sub_0000000140144640();   // 0x0000000140144640
bool sub_000000014014A900(ControllerManager* pManager, int nId);   // 0x000000014014A900

typedef int (*TargetFilterFn)(void* pContext, void* pData, int nId);

// 0x000000014018B520
bool sub_000000014018B520(void* pUnused, void* pContext, void* pData, int nId, TargetFilterFn pfnFilter)
{
    ControllerManager* pManager = sub_0000000140144640();
    if (sub_000000014014A900(pManager, nId) && pfnFilter(pContext, pData, nId))
    {
        return true;
    }

    return false;
}
