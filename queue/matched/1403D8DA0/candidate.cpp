struct D2Object1403D8DA0Strc
{
    char pad0x00[0x0C];
    int nType;                          // 0x0C
};

void sub_00000001403D8A90(void* p1, D2Object1403D8DA0Strc* pObject, void* p3, int nCount);   // 0x00000001403D8A90

// 0x00000001403D8DA0
void sub_00000001403D8DA0(void* p1, D2Object1403D8DA0Strc* pObject, void* p3, int nCount)
{
    if (nCount && (!pObject || pObject->nType != 3))
    {
        sub_00000001403D8A90(p1, pObject, p3, nCount);
    }
}
