#include "D2Assert.h"

// Resets the object's counter at 0x54 when its value at 0x5C is 255 or less, and always clears its flag at 0x6A.
struct Object_14042C930
{
    char unk0x00[0x54];
    int nCounter;       // 0x54
    char unk0x58[0x5C - 0x58];
    int nValue;         // 0x5C
    char unk0x60[0x6A - 0x60];
    bool bFlag;         // 0x6A
};

// 0x000000014042C930
int sub_000000014042C930(void* pUnused, Object_14042C930* pObject)
{
    D2_ASSERT(pObject);
    if ((pObject->nValue & ~0xFF) <= 0)
        pObject->nCounter = 0;
    pObject->bFlag = false;
    return 1;
}
