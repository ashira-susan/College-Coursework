import json, subprocess, matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
P, TL, MU = '#5B2A4E', '#1F6F6B', '#C28F0E'        # plum, teal, mustard
plt.rcParams.update({'font.family':'Liberation Serif','font.size':12,'axes.titlecolor':P,
    'axes.edgecolor':P,'axes.labelcolor':'black','grid.color':TL})
D=json.load(open('verify.json')); R=D['perfect']
col={2:P,3:TL,4:MU}; mk={2:'o',3:'s',4:'^'}
get=lambda b,k:[r[k] for r in R if r['b']==b]; L=lambda b:get(b,'l')
def save(n): plt.tight_layout(); plt.savefig(n,dpi=220,bbox_inches='tight'); plt.close()
def done(ax,t,x,y=None):
    ax.set_title(t,fontsize=12); ax.set_xlabel(x); ax.grid(alpha=.18)
    if y: ax.set_ylabel(y)
    ax.legend(frameon=False,fontsize=10)
F='Liberation Serif'
def dot(n,body): subprocess.run(['dot','-Tpng','-Gdpi=220','-o',n],check=True,input=(
  f'digraph{{fontname="{F}";node[fontname="{F}",fontsize=13,color="{P}",penwidth=1.6];edge[fontname="{F}",fontsize=12,color="{TL}",penwidth=1.3,arrowsize=.6];{body}}}').encode())

# how each line of code becomes a term
dot('f_map.png', f'''rankdir=LR; nodesep=.14; ranksep=.55; node[shape=box,margin="0.14,0.05"];
 a[label="if u = goal: return"]; b[label="if limit = 0: return"]; c[label="for each neighbour v:  path check, add, remove"]; d[label="DLS(v, goal, limit − 1)"];
 node[style=filled,fillcolor="{P}",fontcolor=white];
 A[label="c₁ (part)"]; B[label="base case T(0) = c₀"]; C[label="c₂ · b"]; E[label="b · T(l − 1)",fillcolor="{TL}"];
 a->A; b->B; c->C; d->E;''')

# recursion tree, b = 3, l = 3
s='nodesep=.07; ranksep=.32; node[shape=circle,label="",width=.24,fixedsize=true,style=filled]; edge[arrowhead=none];'
i=0
for lv,c in enumerate([P,TL,MU,'white']):
    for k in range(3**lv):
        s+=f'n{i}[fillcolor="{c}"];'
        if i: s+=f'n{(i-1)//3}->n{i};'
        i+=1
dot('f_tree.png',s)

fig,axs=plt.subplots(1,2,figsize=(9,3))
lv=[0,1,2,3,4,5]
axs[0].bar(lv,[3**i for i in lv],color=[P]*5+[MU],label='calls on level i (b = 3, l = 5)'); done(axs[0],'Work on each level','Level i','Calls')
share=lambda b,l:[b**i/sum(b**j for j in range(l+1))*100 for i in range(l+1)]
for b in (2,3,4): axs[1].plot(range(7),share(b,6),marker=mk[b],color=col[b],label=f'b = {b}')
done(axs[1],'Share of all calls per level (l = 6)','Level i','Percent'); save('f_levels.png')

fig,ax=plt.subplots(figsize=(6.4,3.4))
for b in (2,3,4):
    x=L(b); ax.plot(x,[(b**(l+1)-1)//(b-1) for l in x],color=col[b],label=f'formula, b = {b}')
    ax.plot(x,get(b,'calls'),mk[b],color=col[b],ms=6,label=f'measured, b = {b}')
ax.set_yscale('log'); done(ax,'Calls made by DLS: formula and measurement','Depth limit l','Calls'); save('f_calls.png')

fig,axs=plt.subplots(1,2,figsize=(9,3))
for b in (2,3,4):
    t=get(b,'ms'); x=L(b); k=[i for i in x if i>=3]
    axs[0].plot(k,[t[i]/t[i-1] for i in k],marker=mk[b],color=col[b],label=f'b = {b}')
    axs[0].axhline(b,color=col[b],lw=.8,ls='--')
    axs[1].plot(k,[get(b,'us')[i] for i in k],marker=mk[b],color=col[b],label=f'b = {b}')
axs[0].set_ylim(0,6); done(axs[0],'Time(l) ÷ Time(l − 1)','Depth limit l'); axs[1].set_ylim(0,.8); done(axs[1],'Microseconds per call','Depth limit l'); save('f_time.png')

fig,axs=plt.subplots(1,2,figsize=(9,3))
for b in (2,3,4):
    x=L(b)[1:]; axs[0].plot(x,[r['total']/r['calls'] for r in R if r['b']==b][1:],marker=mk[b],color=col[b],label=f'b = {b}')
    axs[0].axhline(b/(b-1),color=col[b],lw=.8,ls='--')
done(axs[0],'Iterative deepening ÷ last search','Depth d')
x=L(1); axs[1].plot(x,[r['total'] for r in R if r['b']==1],'-o',color=MU,label='b = 1 (corridor)')
x=list(range(15)); axs[1].plot(x,[r['calls'] for r in R if r['b']==1][:15],'-s',color=P,label='one search, b = 1')
done(axs[1],'A corridor: the repetition is costly','Depth d','Calls'); save('f_id.png')

H=D['hospital']; fig,ax=plt.subplots(figsize=(6.4,3))
x=[r['l'] for r in H][1:12]; ax.plot(x,[H[l]['calls']/H[l-1]['calls'] for l in x],'-o',color=P,label='measured calls(l) ÷ calls(l − 1)')
ax.axhline(3.5,color=MU,lw=2,ls='--',label='mean branching 3.5'); ax.set_ylim(0,5)
done(ax,'Growth factor on the 1,000,000-state hospital','Depth limit l'); save('f_hosp.png')
