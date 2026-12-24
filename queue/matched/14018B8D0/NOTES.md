Matched. Two short ranges from the record looked up by 0x140180910, each walked with an explicit `if (nTo >= nFrom)` guard around the for loop; without the guard the loop layout differs by a jump.
