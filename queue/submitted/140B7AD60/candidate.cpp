// libcurl's curl_multi_strerror: names a multi interface result code.

// 0x0000000140B7AD60
const char* sub_0000000140B7AD60(int nError)
{
    switch (nError)
    {
    case -1: return "Please call curl_multi_perform() soon";
    case 0: return "No error";
    case 1: return "Invalid multi handle";
    case 2: return "Invalid easy handle";
    case 3: return "Out of memory";
    case 4: return "Internal error";
    case 5: return "Invalid socket argument";
    case 6: return "Unknown option";
    case 7: return "The easy handle is already added to a multi handle";
    case 8: return "API function called from within callback";
    case 9: return "Wakeup is unavailable or failed";
    case 10: return "A libcurl function was given a bad argument";
    case 11: break;
    }
    return "Unknown error";
}
