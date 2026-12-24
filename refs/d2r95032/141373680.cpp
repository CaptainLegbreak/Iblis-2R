struct sub_0000000141373680_Target
{
    char _00[0x38];
    void* p38;
};

struct sub_0000000141373680_Object
{
    void* p00;
    sub_0000000141373680_Target* pTarget;
};

bool sub_000000014135A490(void* pValue);   // 0x000000014135A490
void sub_0000000141374480(sub_0000000141373680_Target* pTarget, int nValue);   // 0x0000000141374480

// 0x0000000141373680
void sub_0000000141373680(sub_0000000141373680_Object* pObject)
{
    sub_0000000141373680_Target* pTarget = pObject->pTarget;
    if (!sub_000000014135A490(pTarget->p38))
    {
        sub_0000000141374480(pTarget, 1);
    }
}
