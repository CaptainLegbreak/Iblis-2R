An unsigned local (nValue << 1, then |= 1 in an if) keeps the branch; an int local with * 2 becomes or + cmove.
