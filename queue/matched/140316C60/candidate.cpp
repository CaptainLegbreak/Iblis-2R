void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

// Logs why a character could not be saved or joined.
// 0x0000000140316C60
void sub_0000000140316C60_LogSaveError(int nError)
{
    const char* szError;
    switch (nError)
    {
    case 1:
        szError = "SYSERROR_BADCHARVERSION";
        break;
    case 2:
        szError = "SYSERROR_BADCHARQUESTS";
        break;
    case 3:
        szError = "SYSERROR_BADCHARWAYPOINTS";
        break;
    case 4:
        szError = "SYSERROR_BADCHARSTATS";
        break;
    case 5:
        szError = "SYSERROR_BADCHARSKILLS";
        break;
    case 6:
        szError = "SYSERROR_ILLEGALJOIN";
        break;
    case 7:
        szError = "SYSERROR_BADINVENTORY";
        break;
    case 8:
        szError = "SYSERROR_BADDEADBODY";
        break;
    case 9:
        szError = "SYSERROR_BADHEADER";
        break;
    case 10:
        szError = "SYSERROR_BADHIREABLES";
        break;
    case 11:
        szError = "SYSERROR_BADINTRODATA";
        break;
    case 12:
        szError = "SYSERROR_BADITEM";
        break;
    case 13:
        szError = "SYSERROR_BADDEADBODYITEM";
        break;
    case 14:
        szError = "SYSERROR_BADFILE";
        break;
    case 15:
        szError = "SYSERROR_PLAYERLIMITREACHED";
        break;
    case 16:
        szError = "SYSERROR_INVALIDVERSIONID";
        break;
    case 17:
        szError = "SYSERROR_INVALIDDIFFICULTY1";
        break;
    case 18:
        szError = "SYSERROR_INVALIDDIFFICULTY2";
        break;
    case 19:
        szError = "SYSERROR_SOFTCOREJOINHARDCORE";
        break;
    case 20:
        szError = "SYSERROR_HARDCOREJOINSOFTCORE";
        break;
    case 21:
        szError = "SYSERROR_DEADHARDCORE";
        break;
    case 22:
        szError = "SYSERROR_MISSINGCHUNK";
        break;
    case 23:
        szError = "SYSERROR_EXPANSIONGAME";
        break;
    case 24:
        szError = "SYSERROR_NOTEXPANSIONGAME";
        break;
    case 25:
        szError = "SYSERROR_LADDERGAME";
        break;
    case 26:
        szError = "SYSERROR_NOTLADDERGAME";
        break;
    case 27:
        szError = "SYSERROR_BADSHAREDSTASH";
        break;
    case 28:
        szError = "SYSERROR_NOBELTLOADED";
        break;
    case 29:
        szError = "SYSERROR_CHARNEEDSRENAME";
        break;
    default:
        return;
    }
    sub_0000000140BD1C10("SaveError", 4, "<>", 0, szError);
}
