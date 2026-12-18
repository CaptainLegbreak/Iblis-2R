// When the selected index (+0x1B8) is set, passes that entry of the id table at +0x168 to 0x140846190 (tail call);
// else returns 0.

struct sub_000000014027D360_Object
{
    char _unk0x000[0x168];
    int nIds[0x14];                                  // +0x168
    int nSelected;                                   // +0x1B8
};

int sub_0000000140846190(int nId);   // 0x0000000140846190

// 0x000000014027D360
int sub_000000014027D360(const sub_000000014027D360_Object* pObject)
{
    if (pObject->nSelected != -1)
    {
        return sub_0000000140846190(pObject->nIds[pObject->nSelected]);
    }
    return 0;
}
