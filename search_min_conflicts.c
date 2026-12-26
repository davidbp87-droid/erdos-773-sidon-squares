#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
int N,K,*sel,*inset,*sumcnt;long long cost;
static unsigned long long rngs;
unsigned long long xr(){rngs^=rngs<<13;rngs^=rngs>>7;rngs^=rngs<<17;return rngs;}
int rootcost(int idx){int r=sel[idx];int c=sumcnt[2*r*r]-1;for(int i=0;i<K;i++){int s=sel[i];if(s!=r)c+=sumcnt[r*r+s*s]-1;}return c;}
int main(int argc,char**argv){
 N=atoi(argv[1]);K=atoi(argv[2]);double secs=atof(argv[3]);rngs=strtoull(argv[4],0,10)|1;
 sel=malloc(sizeof(int)*K);inset=calloc(N+1,sizeof(int));sumcnt=calloc(2*N*N+1,sizeof(int));
 int *best=malloc(sizeof(int)*K);long long bestcost=1LL<<60;
 struct timespec t0;clock_gettime(CLOCK_MONOTONIC,&t0);
 long long iter=0;int restarts=0;
 while(1){
  restarts++;memset(inset,0,sizeof(int)*(N+1));memset(sumcnt,0,sizeof(int)*(2*N*N+1));cost=0;
  for(int i=0;i<K;i++){
    int bestr=-1;long long bestd=1LL<<60;
    for(int trial=0;trial<40;trial++){int r=1+xr()%N;if(inset[r])continue;
      long long d=sumcnt[2*r*r];for(int j=0;j<i;j++)d+=sumcnt[r*r+sel[j]*sel[j]];
      if(d<bestd){bestd=d;bestr=r;}}
    int r=bestr;sel[i]=r;inset[r]=1;
    for(int j=0;j<i;j++)sumcnt[r*r+sel[j]*sel[j]]++;
    sumcnt[2*r*r]++;cost+=bestd;
  }
  for(long long step=0;step<200000;step++){
   iter++;
   if((step&0x3FFF)==0){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);
     if((t.tv_sec-t0.tv_sec)+(t.tv_nsec-t0.tv_nsec)/1e9>secs)goto done;}
   if(cost<bestcost){bestcost=cost;memcpy(best,sel,sizeof(int)*K);
     printf("N=%d K=%d cost=%lld iter=%lld restart=%d\n",N,K,cost,iter,restarts);fflush(stdout);
     if(cost==0)goto done;}
   // pick conflicted root
   int idx=-1;for(int trial=0;trial<50;trial++){int i=xr()%K;if(rootcost(i)>0){idx=i;break;}}
   if(idx<0)idx=xr()%K;
   int old=sel[idx];int rem=rootcost(idx);
   for(int i=0;i<K;i++){int s=sel[i];if(s!=old)sumcnt[old*old+s*s]--;}
   sumcnt[2*old*old]--;
   // choose replacement minimizing add, with noise
   int bestnw=-1;long long bestadd=1LL<<60;int ties=0;
   for(int nw=1;nw<=N;nw++){if(inset[nw]&&nw!=old)continue;
     long long add=sumcnt[2*nw*nw];for(int i=0;i<K;i++){int s=sel[i];if(s!=old)add+=sumcnt[nw*nw+s*s];}
     if(xr()%100<3)add+=xr()%3; // noise
     if(add<bestadd){bestadd=add;bestnw=nw;ties=1;}
     else if(add==bestadd&&xr()%(++ties)==0)bestnw=nw;
   }
   int nw=bestnw;
   long long add=sumcnt[2*nw*nw];for(int i=0;i<K;i++){int s=sel[i];if(s!=old)add+=sumcnt[nw*nw+s*s];}
   for(int i=0;i<K;i++){int s=sel[i];if(s!=old)sumcnt[nw*nw+s*s]++;}
   sumcnt[2*nw*nw]++;inset[old]=0;inset[nw]=1;sel[idx]=nw;cost+=add-rem;
  }
 }
 done:
 printf("BEST N=%d K=%d cost=%lld iter=%lld restarts=%d\n",N,K,bestcost,iter,restarts);
 for(int i=0;i<K;i++)for(int j=i+1;j<K;j++)if(best[j]<best[i]){int t=best[i];best[i]=best[j];best[j]=t;}
 for(int i=0;i<K;i++)printf("%d%c",best[i],i+1<K?' ':'\n');
 return bestcost!=0;
}
