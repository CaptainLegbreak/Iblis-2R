// The Debug build's source for this function (Iblis-2R-Debug 0x140910CB0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

struct UNIT;

struct D2UnitStrc;
int STATLIST_GetUnitAlignment(D2UnitStrc*);   // 0x000000014020F240
static __forceinline int Call_STATLIST_GetUnitAlignment(UNIT* a0) { return (int)STATLIST_GetUnitAlignment((D2UnitStrc*)a0); }

// 0x000000014020FD60
int sub_000000014020FD60(void* pArg1, void* pArg2)
{
    if (!pArg1 || !pArg2)
        return 0;
    if (pArg1 == pArg2)
        return 1;
    int nLocal1 = Call_STATLIST_GetUnitAlignment((UNIT*)pArg1);
    int nLocal2 = Call_STATLIST_GetUnitAlignment((UNIT*)pArg2);
    switch (nLocal1)
    {
    case 2:
        if (nLocal2 == 2)
            return 1;
        if (nLocal2 == 1)
            return 0;
        if (nLocal2 == 0)
            return 0;
        break;
    case 1:
        if (nLocal2 == 2)
            return 0;
        if (nLocal2 == 1)
            return 0;
        if (nLocal2 == 0)
            return 0;
        break;
    case 0:
        if (nLocal2 == 2)
            return 0;
        if (nLocal2 == 1)
            return 0;
        if (nLocal2 == 0)
            return 1;
    }
    return 0;
}
