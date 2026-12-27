// The Debug build's source for this function (Iblis-2R-Debug 0x143DE7200) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_143DE8620 {
static __forceinline unsigned short sub_0000000143DE8620(char* pArg1)
{
    return pArg1[0] << 8 | pArg1[1];
}

}
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020
#define LogRelease(channel, level, file, line, ...) ((level) < 4 ? (void)0 : (void)sub_0000000140B57020((const char*)channel, level, "<>", 0, (const char*)__VA_ARGS__))
static __forceinline unsigned short sub_0000000143DE8620(char* a0) { return (unsigned short)dbg_143DE8620::sub_0000000143DE8620((char*)a0); }

// 0x0000000140BBA060
int sub_0000000140BBA060(void* pArg1)
{
    switch ((int)sub_0000000143DE8620((char*)pArg1))
    {
    case 16708:
        return 2;
    case 16709:
        return 2;
    case 16710:
        return 2;
    case 16711:
        return 1;
    case 16716:
        return 2;
    case 16717:
        return 2;
    case 16719:
        return 2;
    case 16722:
        return 1;
    case 16723:
        return 1;
    case 16724:
        return 2;
    case 16725:
        return 1;
    case 16730:
        return 2;
    case 16962:
        return 1;
    case 16965:
        return 2;
    case 16967:
        return 2;
    case 16968:
        return 2;
    case 16975:
        return 1;
    case 16978:
        return 1;
    case 16983:
        return 2;
    case 17217:
        return 1;
    case 17224:
        return 2;
    case 17228:
        return 1;
    case 17230:
        return 5;
    case 17231:
        return 1;
    case 17234:
        return 1;
    case 17241:
        return 2;
    case 17242:
        return 2;
    case 17477:
        return 2;
    case 17483:
        return 2;
    case 17498:
        return 2;
    case 17731:
        return 1;
    case 17747:
        return 2;
    case 17993:
        return 2;
    case 18002:
        return 2;
    case 18242:
        return 2;
    case 18258:
        return 2;
    case 18260:
        return 1;
    case 18507:
        return 3;
    case 18510:
        return 1;
    case 18514:
        return 2;
    case 18517:
        return 2;
    case 18756:
        return 3;
    case 18757:
        return 2;
    case 18764:
        return 2;
    case 18766:
        return 3;
    case 18771:
        return 2;
    case 18772:
        return 2;
    case 19024:
        return 3;
    case 19282:
        return 3;
    case 19287:
        return 2;
    case 19522:
        return 2;
    case 19541:
        return 2;
    case 19796:
        return 2;
    case 19800:
        return 1;
    case 19801:
        return 3;
    case 20041:
        return 1;
    case 20044:
        return 2;
    case 20047:
        return 2;
    case 20058:
        return 1;
    case 20301:
        return 2;
    case 20545:
        return 1;
    case 20549:
        return 1;
    case 20556:
        return 2;
    case 20564:
        return 2;
    case 20569:
        return 1;
    case 20801:
        return 2;
    case 21071:
        return 2;
    case 21077:
        return 2;
    case 21313:
        return 2;
    case 21317:
        return 2;
    case 21319:
        return 3;
    case 21321:
        return 2;
    case 21323:
        return 2;
    case 21334:
        return 1;
    case 21576:
        return 3;
    case 21586:
        return 2;
    case 21591:
        return 3;
    case 21825:
        return 2;
    case 21843:
        return 1;
    case 21849:
        return 1;
    case 23105:
        return 2;
    default:
        LogRelease("BGSEnvironmentMap", 4, "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2BackendServices\\src\\BGS\\BGSEnvironmentMap.cpp", 250, "Unknown country code: %s. Defaulting to US", pArg1);
        return 1;
    }
}
