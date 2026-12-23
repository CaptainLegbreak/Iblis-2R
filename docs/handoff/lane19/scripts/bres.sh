for v in $@; do cut -c1-${C:-420} /tmp/b_$v | sed -n 1,3p; sed -n "4,${N:-40}p" /tmp/b_$v | cut -c1-118; done
