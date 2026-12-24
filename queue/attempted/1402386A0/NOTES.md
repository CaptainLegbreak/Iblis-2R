
## 2r-lanes0709-esk (esk), 2026-12-17 00:32:51

Animation6Bframes40,position4C,index58,delta5C,previousDelta60,eventflag6A. Nullframes allzero; otherwise currentframe=position>>8,assertframepointer; copyindexbyte2/deltabyte3; ifoldpositionequal useflagbyte5,elsewalk old>>8+1..current take lastnonzero flag. Returnindexchanged. Native currentframeR9D/tableR11/previousEDI/oldindexR14; naturalfor236norm vs256 promotes framebounds64, changes registerroles. Explicit signed32 start and unsigned64tripcount244norm; cachedtable/changedlocal +intoldFrame variant266norm. Native lazyRBP save only on walking branch notmatched.3compiles, noflags modified.
