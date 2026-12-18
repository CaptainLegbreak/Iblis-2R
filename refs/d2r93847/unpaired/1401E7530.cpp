// 0x00000001401E7530  D2Client\src\UI\Widgets\HireablesPanel.cpp
// D2R-only (hireables panel). Toggles the panel through its three states (0 closed, 1, 2), opening or closing
// panel 0x1D as it goes; 0x14008AF90 decides which of the two open states comes next.

extern int gnHireablesPanelState;   // 0x0000000142A96978

int sub_000000014008AF90_IsExpansion();   // 0x000000014008AF90
void sub_00000001400CD7C0_ClosePanel(int nPanel, int nFlags);   // 0x00000001400CD7C0
void sub_00000001400C7D30_OpenPanel(int nPanel, int nFlags);   // 0x00000001400C7D30

// 0x00000001401E7530
void sub_00000001401E7530_Toggle()
{
    switch (gnHireablesPanelState)
    {
    case 0:
        if (!sub_000000014008AF90_IsExpansion())
        {
            gnHireablesPanelState = 2;
            sub_00000001400C7D30_OpenPanel(0x1D, 0);
        }
        else
        {
            gnHireablesPanelState = 1;
            sub_00000001400CD7C0_ClosePanel(0x1D, 0);
        }
        break;

    case 1:
        if (!sub_000000014008AF90_IsExpansion())
        {
            gnHireablesPanelState = 0;
            sub_00000001400CD7C0_ClosePanel(0x1D, 0);
        }
        else
        {
            gnHireablesPanelState = 2;
            sub_00000001400C7D30_OpenPanel(0x1D, 0);
        }
        break;

    default:
        gnHireablesPanelState = 0;
        sub_00000001400CD7C0_ClosePanel(0x1D, 0);
        break;
    }
}
