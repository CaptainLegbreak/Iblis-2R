// Writes one 8-byte value to each of eight rows (row pitch in bytes).

// 0x0000000140E6E700
void sub_0000000140E6E700(unsigned char* pDestination, long long nPitch, const unsigned long long* pValue)
{
    for (unsigned long long nRow = 0; nRow != 8; ++nRow)
    {
        *reinterpret_cast<unsigned long long*>(pDestination) = *pValue;
        pDestination += nPitch;
    }
}
