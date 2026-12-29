// Independent: spf sieve, divisor generation, O(tau^2) definition pair count.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
int main(int argc,char**argv){
 int N=atoi(argv[1]);
 int *spf=malloc((N+1)*4); for(int i=0;i<=N;i++)spf[i]=i;
 for(long long i=2;i*i<=N;i++) if(spf[i]==i) for(long long j=i*i;j<=N;j+=i) if(spf[j]==j)spf[j]=i;
 uint64_t sum_r=0,sum_tau=0,sum_taup=0,cnt0=0,cnt[21]={0},first[21]={0};
 uint32_t max_r=0,best_r=0,best_tau=1; uint64_t max_n=0,best_n=0,ford=0;
 uint32_t divs[4096];
 for(int n=1;n<=N;n++){
  int x=n,nd=1; divs[0]=1;
  while(x>1){int p=spf[x],e=0; while(x%p==0){x/=p;e++;} long long pw=1; int cur=nd;
   for(int k=1;k<=e;k++){pw*=p; for(int t=0;t<cur;t++)divs[nd++]=divs[t]*pw;}}
  uint32_t r=0; for(int a=0;a<nd;a++)for(int b=0;b<nd;b++) if(divs[a]<divs[b] && divs[b]<2ULL*divs[a]) r++;
  // taup via bucket bitmask (n<=1e7 <2^24)
  uint32_t mask=0; for(int a=0;a<nd;a++) mask|=1u<<(31-__builtin_clz(divs[a]));
  uint32_t taup=__builtin_popcount(mask);
  sum_r+=r;sum_tau+=nd;sum_taup+=taup; if(!r)cnt0++;
  for(int K=0;K<=20;K++) if(r>(uint64_t)K*nd){cnt[K]++; if(!first[K])first[K]=n;}
  if(r>max_r){max_r=r;max_n=n;}
  if((uint64_t)r*best_tau>(uint64_t)best_r*nd){best_r=r;best_tau=nd;best_n=n;}
  if((uint64_t)(2*r+nd)*taup<(uint64_t)nd*nd)ford++;
  if(n==1000000||n==10000000||n==N){
   printf("{\"N\":%d,\"sum_r\":%llu,\"sum_tau\":%llu,\"sum_taup\":%llu,\"cnt_r0\":%llu,\"max_r\":%u,\"max_r_n\":%llu,\"best_ratio_r\":%u,\"best_ratio_tau\":%u,\"best_ratio_n\":%llu,\"ford_fail\":%llu,\"cnt_r_gt_Ktau\":[",
   n,(unsigned long long)sum_r,(unsigned long long)sum_tau,(unsigned long long)sum_taup,(unsigned long long)cnt0,max_r,(unsigned long long)max_n,best_r,best_tau,(unsigned long long)best_n,(unsigned long long)ford);
   for(int K=0;K<=20;K++)printf("%s%llu",K?",":"",(unsigned long long)cnt[K]);
   printf("],\"first_r_gt_Ktau\":[");
   for(int K=0;K<=20;K++)printf("%s%llu",K?",":"",(unsigned long long)first[K]);
   printf("]}\n");
  }
 }
 return 0;
}
