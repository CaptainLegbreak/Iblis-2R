# 0x1414D2B40

Grow an int array: rounds the size past the next multiple of 32 (n += 64 - n % 32), reallocs (0x14157A9FC, declared here as returning the block, with iblis: differs), zeroes the new entries re-reading the count each pass. Writing the rounded size as a separate nNewCount = n + (64 - n % 32) folds into sub/add and does not match; 'n += 64 - n % 32' does.
