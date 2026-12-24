char* sub_00000001414E0E28(char* pString, int nCharacter);   // 0x00000001414E0E28
// Parses a dotted IPv4 address ("a.b.c.d") into four bytes; the first parameter is the scratch value.


// 0x0000000140B26960
int sub_0000000140B26960(unsigned int nScratch, const char* szAddress, unsigned int* pAddress)
{
    int bSawDigit = 0;
    int nOctets = 0;
    unsigned char* pOctet = reinterpret_cast<unsigned char*>(&nScratch);
    *pOctet = 0;
    int nCharacter;
    while ((nCharacter = *szAddress++) != '\0')
    {
        static char szDigits[] = "0123456789";
        char* pDigit = sub_00000001414E0E28(szDigits, nCharacter);
        if (pDigit != nullptr)
        {
            if (bSawDigit && *pOctet == 0)
                return 0;
            unsigned int nValue = static_cast<unsigned int>(*pOctet * 10 + (pDigit - szDigits));
            if (nValue > 255)
                return 0;
            *pOctet = static_cast<unsigned char>(nValue);
            if (!bSawDigit)
            {
                if (++nOctets > 4)
                    return 0;
                bSawDigit = 1;
            }
        }
        else if (nCharacter == '.' && bSawDigit)
        {
            if (nOctets == 4)
                return 0;
            *++pOctet = 0;
            bSawDigit = 0;
        }
        else
            return 0;
    }
    if (nOctets < 4)
        return 0;
    *pAddress = nScratch;
    return 1;
}
