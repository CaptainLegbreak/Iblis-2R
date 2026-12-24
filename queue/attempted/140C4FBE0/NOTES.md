
## 2r-cx7a (claude), 2026-12-24 05:03:32Z

only one register: at +0x29C the name of the child to remove is kept in r11 in the original, in rbx here (lea r11, name before the loop; mov rdx, r11 in it). Tried: a find function that returns the slot, a reference or a one-member class for the name, a static array, a for(;;) comparison, and 278 s of random search (its 3-byte result compares with the wrong first letter: don't use it). Reference build: MiniMenuPanel::OnLoaded.
