struct Panel_140C7D220
{
    char aUnknown000[0x2D8];
    unsigned char nKind;                    // 0x2D8
};
void sub_0000000140C41900(Panel_140C7D220* pPanel);   // 0x0000000140C41900

// Opens the item list panel as kind 1.
// 0x0000000140C7D220
void sub_0000000140C7D220(Panel_140C7D220* pPanel)
{
    pPanel->nKind = 1;
    sub_0000000140C41900(pPanel);
}
