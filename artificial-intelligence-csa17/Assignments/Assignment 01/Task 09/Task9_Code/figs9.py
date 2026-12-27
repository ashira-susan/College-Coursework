import json, matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt, matplotlib.patheffects as pe
plt.rcParams.update({'font.family':'Liberation Serif','font.size':12,'hatch.linewidth':.6})
D=json.load(open('results9.json')); R=D['results']; A=D['average']
N=[1000,10000,100000,1000000]; X=['10³','10⁴','10⁵','10⁶']; M=['BFS','UCS','IDDFS']
C={'BFS':'#B7A4E8','UCS':'#F7DE8B','IDDFS':'#F29FB0'}
MK={'BFS':'o','UCS':'s','IDDFS':'^'}; LS={'BFS':'-','UCS':'--','IDDFS':':'}; H={'BFS':'','UCS':'///','IDDFS':'...'}
get=lambda rows,a,k,case=None:[r[k] for r in rows if r['alg']==a and (case is None or r['case']==case)]
def save(n): plt.tight_layout(); plt.savefig(n,dpi=220,bbox_inches='tight'); plt.close()

def line(ax,y,a,err=None):
    ax.plot(range(4),y,ls=LS[a],color=C[a],lw=3,marker=MK[a],ms=9,mec='black',mew=.8,label=a,
            path_effects=[pe.Stroke(linewidth=4.4,foreground='black'),pe.Normal()])
    if err: ax.errorbar(range(4),y,yerr=err,fmt='none',ecolor='black',capsize=4)
def style(ax,t,y=None,log=True):
    ax.set_title(t,fontsize=12); ax.set_xticks(range(4),X); ax.set_xlabel('States')
    if log: ax.set_yscale('log')
    if y: ax.set_ylabel(y)
def bars(ax,vals,labels=False,fmt='{:,.0f}'):
    for i,a in enumerate(M):
        b=ax.bar([x+(i-1)*.27 for x in range(len(vals[a]))],vals[a],.27,color=C[a],edgecolor='black',lw=.8,hatch=H[a],label=a)
        if labels: ax.bar_label(b,labels=[fmt.format(v) for v in vals[a]],fontsize=9,padding=2)

fig,axs=plt.subplots(1,2,figsize=(10,3.6))
for ax,k,t in zip(axs,['gen','exp'],['Nodes generated','Nodes expanded']):
    for a in M: line(ax,get(R,a,k,'deep ward'),a)
    style(ax,t+' (deep ward)')
axs[0].legend(frameon=False); save('g_nodes.png')

fig,axs=plt.subplots(1,2,figsize=(10,3.6),sharey=True)
for ax,case in zip(axs,['deep ward','unreachable']):
    v={a:get(R,a,'front',case) for a in M}
    bars(ax,v); style(ax,'Maximum frontier: '+case)
axs[0].set_ylabel('Entries'); axs[0].legend(frameon=False); save('g_front.png')

fig,axs=plt.subplots(1,2,figsize=(10,3.8),sharey=True)
for ax,case in zip(axs,['deep ward','unreachable']):
    for a in M: line(ax,get(R,a,'ms',case),a,get(R,a,'sd',case))
    style(ax,'Time: '+case)
for i in (2,3):
    y=get(R,'IDDFS','ms','unreachable')[i]
    axs[1].annotate('stopped\nat cap',(i,y),xytext=(0,14),textcoords='offset points',ha='center',fontsize=10)
axs[1].set_ylim(top=5e4); axs[0].set_ylabel('Milliseconds (mean of 5 runs)'); axs[0].legend(frameon=False); save('g_time.png')

cases=['near ward','middle ward','deep ward','unreachable']
fig,ax=plt.subplots(figsize=(10,3.6))
bars(ax,{a:[r['gen'] for r in R if r['n']==1000000 and r['alg']==a and r['case'] in cases] for a in M},True)
ax.set_yscale('log'); ax.set_ylim(.5,5e8); ax.set_xticks(range(4),['near ward','middle ward','deep ward','unreachable (IDDFS capped)'])
ax.set_ylabel('Nodes generated'); ax.set_title('Effect of the request, 10⁶ states',fontsize=12); ax.legend(frameon=False,ncol=3,loc='upper left'); save('g_cases.png')

fig,axs=plt.subplots(1,3,figsize=(10,3.2))
for ax,k,t in zip(axs,['gen','front','ms'],['Nodes generated','Maximum frontier','Time per request (ms)']):
    for a in M: line(ax,get(A,a,k),a)
    style(ax,t)
axs[0].legend(frameon=False); save('g_avg.png')

fig,axs=plt.subplots(1,2,figsize=(10,3.6))
bars(axs[0],{a:get(R,a,'cost','deep ward') for a in M},True); style(axs[0],'Path cost to the deep ward','Travel time',False); axs[0].set_ylim(0,80)
bars(axs[1],{a:get(A,a,'optimal') for a in M},True); style(axs[1],'Optimal routes out of 20 wards',None,False); axs[1].set_ylim(0,27)
axs[0].legend(frameon=False,ncol=3,loc='upper left'); save('g_cost.png')
