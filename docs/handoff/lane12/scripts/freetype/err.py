import sys; sys.path.insert(0,'/root'); from bt import *
import common
for p in sys.argv[1:]:
    rc,o=common.run_cl([p],os.path.dirname(p),[]); print(p,rc); print('\n'.join([l for l in o.splitlines() if 'error' in l][:8]))
