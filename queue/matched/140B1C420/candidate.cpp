// Names a disk read error code.

// 0x0000000140B1C420
const char* sub_0000000140B1C420(int nError)
{
    switch (nError)
    {
    case 0: return "No Error";
    case 1: return "Read not sector aligned";
    case 2: return "First ReadFileChecked() Failed";
    case 3: return "Disk Buffer Alloc Failed";
    case 4: return "ReadFileUnbuffered() Failed";
    case 5: return "Second ReadFileChecked() Failed";
    case 6: return "Uninteresting case failure";
    case 7: return "Unrecognized compression scheme";
    case 8: return "Decompression failed";
    case 9: return "Bad sector offset";
    }
    return "Unknown error";
}
