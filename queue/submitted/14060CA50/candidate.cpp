// The Debug build's source for this function (Iblis-2R-Debug 0x141611260) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1408DC050 {
static __forceinline bool bcIsDigit(unsigned int nArg1)
{
    return nArg1 >= 48 && nArg1 <= 57;
}

}
static __forceinline bool bcIsDigit(unsigned int a0) { return dbg_1408DC050::bcIsDigit((unsigned int)a0); }

// 0x000000014060CA50
void* sub_000000014060CA50(char* pArg1, char cArg2)
{
    char* pLocal1 = nullptr;
    unsigned char nLocal2 = 0;
    while (pArg1 && *pArg1)
    {
        char cLocal3 = *pArg1;
        if (cLocal3 == 37)
        {
            if (nLocal2)
                nLocal2 = 0;
            else
                nLocal2 = 1;
        }
        else if (cLocal3 == 100 || cLocal3 == 105 || cLocal3 == 117 || cLocal3 == 120 || cLocal3 == 88 || cLocal3 == 111 || cLocal3 == 101 || cLocal3 == 69 || cLocal3 == 102 || cLocal3 == 70 || cLocal3 == 103 || cLocal3 == 71 || cLocal3 == 97 || cLocal3 == 65 || cLocal3 == 115 || cLocal3 == 99 || cLocal3 == 112 || cLocal3 == 67 || cLocal3 == 115 || cLocal3 == 110)
            nLocal2 = 0;
        else if (cLocal3 == 45 || cLocal3 == 43 || cLocal3 == 32 || cLocal3 == 35 || cLocal3 == 46 || cLocal3 == 73 || cLocal3 == 104 || cLocal3 == 108 || cLocal3 == 76 || cLocal3 == 113 || cLocal3 == 122 || cLocal3 == 116 || cLocal3 == 106 || cLocal3 == 119)
        {
        }
        else if (bcIsDigit(cLocal3))
        {
            if (nLocal2 && cLocal3 == cArg2)
            {
                pLocal1 = pArg1;
                break;
            }
            nLocal2 = 0;
        }
        else if (nLocal2)
            nLocal2 = 0;
        ++pArg1;
    }
    return pLocal1;
}
