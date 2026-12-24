struct Status_140B41BA0
{
    int n;
};

// The error a download's status stands for: an HTTP code, or one of the client's own.
// 0x0000000140B41BA0
unsigned char sub_0000000140B41BA0(const Status_140B41BA0& tStatus)
{
    switch (tStatus.n)
    {
    case -2: return 0x11;
    case 0: return 2;
    case 200: case 204: case 206: return 0;
    case 403: return 1;
    case 404: case 416: return 6;
    case 500: case 502: case 503: case 504: return 1;
    case 100: case 402:
    default: return 1;
    }
}
