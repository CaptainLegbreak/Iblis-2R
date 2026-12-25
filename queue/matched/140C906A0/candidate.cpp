struct Panel_140C906A0
{
    char aUnknown000[0x2D8];
    unsigned char nKind;                    // 0x2D8
};
void sub_0000000140C41900(Panel_140C906A0* pPanel);   // 0x0000000140C41900

// Opens the item list panel as kind 2.
// 0x0000000140C906A0
void sub_0000000140C906A0(Panel_140C906A0* pPanel)
{
    pPanel->nKind = 2;
    sub_0000000140C41900(pPanel);
}
