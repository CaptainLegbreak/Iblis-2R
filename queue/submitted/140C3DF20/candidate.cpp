struct Panel_140C3DF20
{
    char aUnknown000[0x2D8];
    unsigned char nKind;                    // 0x2D8
};
void sub_0000000140C41900(Panel_140C3DF20* pPanel);   // 0x0000000140C41900

// Opens the item list panel as kind 0.
// 0x0000000140C3DF20
void sub_0000000140C3DF20(Panel_140C3DF20* pPanel)
{
    pPanel->nKind = 0;
    sub_0000000140C41900(pPanel);
}
