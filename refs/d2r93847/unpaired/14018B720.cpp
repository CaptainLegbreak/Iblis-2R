// 0x000000014018B720  Source/D2Client/Game/TargetingController.cpp
// D2R-only (controller targeting): whether any of the 16 controller slots holds a usable target id (0x140117D20 per
// slot, 0x14014A900 on the controller manager) that the given filter accepts. A member: the object in rcx is not used.

struct ControllerManager;

int sub_0000000140117D20(int nSlot);   // 0x0000000140117D20
ControllerManager* sub_0000000140144640();   // 0x0000000140144640
bool sub_000000014014A900(ControllerManager* pManager, int nId);   // 0x000000014014A900

typedef int (*TargetFilterFn)(void* pContext, void* pData, int nId);

// 0x000000014018B720
bool sub_000000014018B720(void* pUnused, void* pContext, void* pData, TargetFilterFn pfnFilter)
{
    for (int nSlot = 0; nSlot < 16; ++nSlot)
    {
        const int nId = sub_0000000140117D20(nSlot);
        ControllerManager* pManager = sub_0000000140144640();
        if (sub_000000014014A900(pManager, nId) && pfnFilter(pContext, pData, nId))
        {
            return true;
        }
    }

    return false;
}
