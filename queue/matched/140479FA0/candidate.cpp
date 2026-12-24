struct Cursor_140479FA0 { const unsigned char* pCur; void* p8; const unsigned char* pEnd; };

// 0x0000000140479FA0
unsigned char sub_0000000140479FA0(Cursor_140479FA0** ppCursor)
{
    Cursor_140479FA0* pCursor = *ppCursor;
    if (pCursor->pCur == pCursor->pEnd)
        return 0;
    return *pCursor->pCur;
}
