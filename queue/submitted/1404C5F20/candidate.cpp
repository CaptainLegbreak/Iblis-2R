struct Cursor_1404C5F20 { const unsigned char* pCur; void* p8; const unsigned char* pEnd; };

// 0x00000001404C5F20
unsigned char sub_00000001404C5F20(Cursor_1404C5F20** ppCursor)
{
    Cursor_1404C5F20* pCursor = *ppCursor;
    if (pCursor->pCur == pCursor->pEnd)
        return 0;
    return *pCursor->pCur;
}
