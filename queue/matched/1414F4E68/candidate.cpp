// Leap-year test on a tm-style year (years since 1900), as the C runtime's time code writes it.

// 0x00000001414F4E68
bool sub_00000001414F4E68(long long nYear)
{
    if (nYear % 4 == 0 && nYear % 100 != 0)
        return true;
    if ((nYear + 1900) % 400 == 0)
        return true;
    return false;
}
