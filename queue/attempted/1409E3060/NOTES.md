
## 2r-cl07 (claude), 2026-12-22 12:12:57Z

# 0x1409E3060

FreeType cff_size_select (cffobjs.c): stores the strike index (+0x40), calls FT_Select_Metrics (0x1409D7DC0), and when the hinter globals funcs exist (cff_size_get_globals_funcs 0x1409E2C30) sets the scale of the top font and of every subfont (rescaled with FT_MulDiv 0x1409D57E0 when its units_per_em differs from the top font). Types follow the cff_size_init unit (0x1409E2F20).

Logic matches the FreeType source. The remaining difference is LTCG knowledge about FT_MulDiv the compiler cannot have in one unit: the original loads x_scale and y_scale once before the compare (so FT_MulDiv is known not to write memory) and calls FT_MulDiv the second time without setting r8 again (so it is known to keep r8). That moves our register choice.
