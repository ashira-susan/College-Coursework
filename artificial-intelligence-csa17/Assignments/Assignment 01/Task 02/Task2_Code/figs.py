import json, matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
plt.rcParams.update({'font.family':'Liberation Serif','font.size':12})
R=json.load(open('counts.json')); N=[1e3,1e4,1e5,1e6]
get=lambda a,k:[r[k] for r in R if r['alg']==a]
S=[('-','o','black'),('--','s','#555'),(':','^','#222')]
def save(n): plt.tight_layout(); plt.savefig(n,dpi=220,bbox_inches='tight'); plt.close()
def axes(ax,t):
    ax.set_xscale('log'); ax.set_xlabel('States'); ax.set_title(t,fontsize=12); ax.grid(alpha=.25)

fig,axs=plt.subplots(1,3,figsize=(9,3.2))
for ax,a in zip(axs,['BFS','UCS','IDDFS']):
    keys=[('succ','successors','-','o'),('insert','insertions','--','s'),('expand','expansions',':','^')]
    if a=='UCS': keys.append(('compare','comparisons','-.','D'))
    for k,l,ls,m in keys: ax.plot(N,get(a,k),ls=ls,marker=m,color='black' if k in('succ','compare') else '#666',label=l)
    axes(ax,a); ax.set_yscale('log'); ax.legend(frameon=False,fontsize=9)
save('f_counts.png')

fig,ax=plt.subplots(figsize=(6,3))
for a,(ls,m,c) in zip(['BFS','UCS','IDDFS'],S): ax.plot(N,get(a,'us'),ls=ls,marker=m,color=c,label=a)
axes(ax,'Time per successor generated (microseconds)'); ax.set_ylim(0,2); ax.legend(frameon=False); save('f_time.png')

fig,ax=plt.subplots(figsize=(6,3))
ax.plot(N,[u/b for u,b in zip(get('UCS','us'),get('BFS','us'))],'-o',color='black',label='UCS time per successor ÷ BFS time per successor')
ax.plot(N,[c/s for c,s in zip(get('UCS','compare'),get('UCS','succ'))],'--s',color='#555',label='UCS key comparisons per successor')
axes(ax,'Why successors alone do not explain UCS'); ax.set_ylim(0,10); ax.legend(frameon=False,fontsize=10); save('f_ucs.png')

fig,ax=plt.subplots(figsize=(5,2.4))
b=ax.bar(['0','1','2','3'],[0,1,4,10],color='#888',edgecolor='black'); ax.bar_label(b)
ax.set_xlabel('Depth limit'); ax.set_title('IDDFS successors on the sample map (total 15)',fontsize=12); ax.set_ylim(0,12); save('f_limit.png')
