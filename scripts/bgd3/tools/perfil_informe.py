import sys, subprocess, collections, os
maps=[]; pcs=[]; part=0
for l in open(sys.argv[1]):
    if l.startswith('---'): part=1; continue
    if part: pcs.append(int(l,16)); continue
    f=l.split()
    if len(f)>=6 and 'x' in f[1]:
        a,b=(int(x,16) for x in f[0].split('-')); maps.append((a,b,int(f[2],16),f[5]))
bylib=collections.defaultdict(list); other=0
for p in pcs:
    for a,b,off,path in maps:
        if a<=p<b: bylib[path].append(p-a+off); break
    else: other+=1
res=collections.Counter(); libs=collections.Counter()
for path,ad in bylib.items():
    base=os.path.basename(path); libs[base]+=len(ad)
    if not os.path.exists(path) or ('bgd' not in base and 'mod_' not in base): res[base+':*']+=len(ad); continue
    out=subprocess.run(['addr2line','-f','-e',path],input='\n'.join(hex(x) for x in ad),capture_output=True,text=True).stdout.split('\n')
    for i in range(len(ad)): res[base+':'+out[2*i]]+=1
t=len(pcs)
print('muestras',t,' por libreria:',', '.join('%s %.1f%%'%(k,100*v/t) for k,v in libs.most_common(8)))
for k,v in res.most_common(22): print('%5.1f%% %6d  %s'%(100*v/t,v,k))
