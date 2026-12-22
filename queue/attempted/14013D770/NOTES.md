
## 2r-m14k (claude), 2026-12-22 13:45:24Z

2r-m14k, 2026-12-22: two inlined SetPanel calls (full body in 0x1401560B0). Structure complete. Ours keeps the address of an action name in a saved register and
loads the "PanelManager" hash start twice; the original keeps the three hash starts in registers and takes the string addresses each time. About 20 forms of the choice
between open and close were tried, and automut from the best one, with no effect on which constant is kept.
