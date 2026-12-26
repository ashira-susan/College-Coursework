import json, subprocess, matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
plt.rcParams.update({'font.family':'Liberation Serif','font.size':12})
D=json.load(open('cases.json'))
def save(n): plt.tight_layout(); plt.savefig(n,dpi=220,bbox_inches='tight'); plt.close()
F='Liberation Serif'
def dot(n,body): subprocess.run(['dot','-Tpng','-Gdpi=220','-o',n],input=f'digraph{{fontname="{F}";node[fontname="{F}",shape=circle,width=.34,fixedsize=true,fontsize=12];edge[fontname="{F}",fontsize=11,arrowsize=.5];{body}}}'.encode(),check=True)
s='nodesep=.08;ranksep=.35;'
for u in range(40):
    fill={13:',style=filled,fillcolor="white",penwidth=3',26:',style=filled,fillcolor="#bbbbbb"',39:',style=filled,fillcolor="#444444",fontcolor=white'}.get(u,'')
    lab={0:'P',13:'B',26:'M',39:'W'}.get(u,'')
    s+=f'n{u}[label="{lab}"{fill}];'
    for k in (1,2,3):
        if 3*u+k<40: s+=f'n{u}->n{3*u+k};'
dot('f_tree.png',s)
dot('f_detour.png','rankdir=LR;nodesep=.2;P[style=filled,fillcolor="#dddddd"];W[style=filled,fillcolor="#bbbbbb"];'
 'a[label=""];b[label=""];c[label=""];T[shape=box,fixedsize=false,label="large side wing\\nevery corridor costs 1\\nall locations have g < 10"];'
 'P->a[label="1"];P->b[label="1"];P->c[label="1"];P->W[label=" 10 ",penwidth=2.5];a->T;b->T;c->T;')

# exact cases on perfect ternary trees: lines = formulas, markers = measured
def S(b,d): return sum(b**i for i in range(1,d+1))
ds=range(2,9)
def fm(a,d):
    e=sum(S(3,l) for l in range(1,d))
    return {'BFS':(S(3,d-1)+1,S(3,d-1)+(3**d+1)/2,S(3,d)),'IDDFS':(e+d,e+(S(3,d)+d)/2,e+S(3,d))}[a]
fig,axs=plt.subplots(1,2,figsize=(8,3.2),sharey=True)
for ax,a in zip(axs,['BFS','IDDFS']):
    for i,(l,ls,m) in enumerate([('best',':','^'),('average','--','s'),('worst','-','o')]):
        ax.plot(ds,[fm(a,d)[i] for d in ds],ls,color='black',label=l)
        pts=[(r[1],r[3+i]) for r in D['tree'] if r[0]==3 and r[2]==a]
        ax.plot(*zip(*pts),m,color='#555',ms=7)
    ax.set_yscale('log'); ax.set_title(a,fontsize=12); ax.set_xlabel('Goal depth d (b = 3)'); ax.grid(alpha=.25); ax.legend(frameon=False)
axs[0].set_ylabel('Successors generated'); save('f_cases.png')

fig,axs=plt.subplots(1,3,figsize=(9,2.8),sharey=True)
for ax,a in zip(axs,['BFS','UCS','IDDFS']):
    ax.hist([x[0]/1000 for x in D['dist'][a]],bins=12,color='#888',edgecolor='black'); ax.set_title(a,fontsize=12); ax.set_xlabel('Successors (thousands)')
axs[0].set_ylabel('Wards (of 200)'); save('f_hist.png')

fig,axs=plt.subplots(1,2,figsize=(8,3))
x=D['dist']['BFS']; axs[0].scatter([t[1] for t in x],[t[0]/1000 for t in x],s=12,color='black'); axs[0].set_xlabel('Moves to the ward (depth)'); axs[0].set_title('BFS',fontsize=12)
x=D['dist']['UCS']; axs[1].scatter([t[2] for t in x],[t[0]/1000 for t in x],s=12,color='black'); axs[1].set_xlabel('Cheapest travel time C*'); axs[1].set_title('UCS',fontsize=12)
axs[0].set_ylabel('Successors (thousands)')
for ax in axs: ax.grid(alpha=.25)
save('f_scatter.png')
