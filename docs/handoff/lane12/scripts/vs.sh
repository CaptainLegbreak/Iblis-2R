va=$1; nm=$2; shift 2; timeout 116 python3 /root/vv.py $va $nm "$@" 2>/dev/null | sed 's/(\([0-9]*\), /\1 /' | grep -v ERR| sort -k2n | head -${N:-15}
