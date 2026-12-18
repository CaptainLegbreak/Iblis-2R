// DependencySystem.cpp: runs 0x1414078F0, then 0x141407DF0, on the object; returns 0.

void sub_00000001414078F0(void* pObject);   // 0x00000001414078F0
void sub_0000000141407DF0(void* pObject);   // 0x0000000141407DF0

// 0x00000001414078D0
int sub_00000001414078D0(void* pObject)
{
    sub_00000001414078F0(pObject);
    sub_0000000141407DF0(pObject);
    return 0;
}
