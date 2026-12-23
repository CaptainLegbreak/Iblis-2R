/root/pas.sh $(python3 - <<'P'
import pickle,os
print(' '.join(r[0][9:] for r in pickle.load(open('/root/x/ft/2.9.1.res','rb')) if not os.path.exists('/root/x/ft/done/'+r[0][9:]) and r[3]>=.5))
P
) > /root/x/pas.out 2>&1; echo done >> /root/x/pas.out
