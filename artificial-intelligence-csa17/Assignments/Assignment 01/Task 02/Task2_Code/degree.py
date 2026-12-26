import json, collections, matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
from search import build_hospital
adj,_=build_hospital(100_000,42)
d=collections.Counter(len(a) for a in adj[:-1])      # last vertex is isolated
json.dump(sorted(d.items()),open('degree.json','w')); print(sorted(d.items()))
plt.rcParams.update({'font.family':'Liberation Serif','font.size':12})
fig,ax=plt.subplots(figsize=(6,2.7))
b=ax.bar([str(k) for k,_ in sorted(d.items())],[v for _,v in sorted(d.items())],color='#888',edgecolor='black')
ax.bar_label(b,labels=[f'{v/999.99:.1f}%' for _,v in sorted(d.items())],fontsize=9)
ax.set_xlabel('Number of neighbours of a location'); ax.set_ylabel('Locations'); ax.margins(y=.15)
plt.tight_layout(); plt.savefig('f_degree.png',dpi=220)
